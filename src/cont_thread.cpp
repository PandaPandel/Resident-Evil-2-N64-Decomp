#include "common.h"
#include "boot_api.h"
#include "sched.h"
#include "cont_thread.h"

static OSMesgQueue gContRequestQueue;
static OSMesg gContRequestMesgs[40];
static OSMesgQueue gContSiQueue;
static OSMesg gContSiMesgs[4];
static OSTimer gRumbleTimer;
static OSContStatus gContStatuses[MAXCONTROLLERS];

u8 gContBitPattern;
OSPfs gContPfs[MAXCONTROLLERS];
u8 gContPakStates[MAXCONTROLLERS]; /* 0: none, 1: memory, 2: rumble, 3: rumbling */
s32 gContRequestKind; /* the request being served; 1000 while waiting */
u32 gRumbleInitResult; /* what osMotorInit last said */
ContRequest gRumbleRequestMesgs[MAXCONTROLLERS];
RumblePulseRequest gRumblePulseArgs[MAXCONTROLLERS];
PakInitRequest gRumbleInitArgs[MAXCONTROLLERS];

void cont_send_request(ContRequest *request) {
    osSendMesg(&gContRequestQueue, request, 0);
    osYieldThread();
}

void cont_read_and_reply(ContReadRequest *request) {
    osContStartReadData(&gContSiQueue);
    osRecvMesg(&gContSiQueue, 0, 1);
    osSendMesg(request->done_queue, request->done_msg, 0);
}

void rumble_init_pak(PakInitRequest *request) {
    *request->result = osMotorInit(&gContSiQueue, &gContPfs[request->channel], request->channel);
    if (*request->result == 0) {
        gContPakStates[request->channel] = 2;
    } else {
        gContPakStates[request->channel] = 0;
    }
    if (request->done_queue != NULL) {
        osSendMesg(request->done_queue, 0, 0);
    }
}

void rumble_step_pulse(ContRequest *msg) {
    RumblePulseRequest *x = msg->args;
    u32 delay;

    if (gContPakStates[x->channel] == 3) {
        if (x->steps & 1) {
            if (x->off_time > 150 || x->steps == 1) {
                delay = x->off_time;
                osMotorStop(&gContPfs[x->channel]);
            } else {
                delay = 0;
            }
        } else {
            if (x->on_time > 150) {
                delay = x->on_time;
                osMotorStart(&gContPfs[x->channel]);
            } else {
                delay = 0;
            }
        }
        if (--x->steps == 0) {
            gContPakStates[x->channel] = 2;
            if (x->done_queue != NULL) {
                osSendMesg(x->done_queue, 0, 0);
            }
        } else if (delay != 0) {
            osSetTimer(&gRumbleTimer, delay, 0, &gContRequestQueue, msg);
        } else {
            rumble_step_pulse(msg);
        }
    }
}

void rumble_start_pulses(ContRequest *msg) {
    RumblePulseRequest *x = msg->args;

    if (gContPakStates[x->channel] == 2) {
        gContPakStates[x->channel] = 3;
        msg->kind = 8;
        if (x->start_delay > 100) {
            osSetTimer(&gRumbleTimer, x->start_delay, 0, &gContRequestQueue, msg);
        } else {
            rumble_step_pulse(msg);
        }
    }
}

void rumble_stop(s32 channel) {
    OSPfs *pfs = &gContPfs[channel];

    if (osMotorInit(&gContSiQueue, pfs, channel) == 0) {
        osMotorStop(pfs);
        osMotorStop(pfs);
        osMotorStop(pfs);
    }
}

void pfs_init_pak(PakInitRequest *request) {
    *request->result = osPfsInitPak(&gContSiQueue, &gContPfs[request->channel], request->channel);
    if (*request->result == 0) {
        gContPakStates[request->channel] = 1;
    } else {
        gContPakStates[request->channel] = 0;
    }
    osSendMesg(request->done_queue, 0, 0);
}

void pfs_read_file_states(PakStatesRequest *request) {
    s32 i;
    u32 r;

    if (gContPakStates[request->port] != 1) {
        *request->state = 0xFFFF;
        return;
    }
    *request->state = 0;
    for (i = 0; i < 16; i++) {
        request->state_errors[i] = r = osPfsFileState(&gContPfs[request->port], i, &request->states[i]);
        if (r < 5) {
            if (r != 0) {
                *request->state = r;
            }
        }
    }
    osSendMesg(request->queue, 0, 0);
}

void pfs_find_and_rw_file(PakFileRequest *request) {
    *request->state = osPfsFindFile(&gContPfs[request->port], request->company, request->game,
                                request->name, request->ext, &request->file_no);
    switch (*request->state) {
        case 1:
        case 2:
        case 3:
        case 4:
            osSendMesg(request->queue, 0, 0);
            return;
        case 5:
            if (request->rw_flag == 0) {
                osSendMesg(request->queue, 0, 0);
                return;
            }
            *request->state = osPfsAllocateFile(&gContPfs[request->port], request->company,
                                            request->game, request->name, request->ext, request->size,
                                            &request->file_no);
            switch (*request->state) {
                case 1:
                case 2:
                case 3:
                case 4:
                case 5:
                case 7:
                case 8:
                case 9:
                    osSendMesg(request->queue, 0, 0);
                    return;
            }
            break;
    }
    *request->state = osPfsReadWriteFile(&gContPfs[request->port], request->file_no, request->rw_flag,
                                     request->offset, request->size, request->buf);
    osSendMesg(request->queue, 0, 0);
}

/* the controller thread: serves the requests cont_send_request sends, one at a time, by kind */
void cont_thread_main(void *arg) {
    ContRequest *m;

    osCreateMesgQueue(&gContSiQueue, gContSiMesgs, 4);
    osSetEventMesg(OS_EVENT_SI, &gContSiQueue, (OSMesg) 1);
    osCreateMesgQueue(&gContRequestQueue, gContRequestMesgs, 0x28);
    osContInit(&gContSiQueue, &gContBitPattern, gContStatuses);
    for (;;) {
        gContRequestKind = 1000;
        osRecvMesg(&gContRequestQueue, (OSMesg *)&m, 1);
        gContRequestKind = m->kind;
        switch (m->kind) {
            case 1:
                cont_read_and_reply(m->args);
                break;
            case 2:
                rumble_init_pak(m->args);
                break;
            case 4:
                rumble_stop((s32)m->args);
                break;
            case 3:
                rumble_start_pulses(m);
                break;
            case 8:
                rumble_step_pulse(m);
                break;
            case 5:
                pfs_init_pak(m->args);
                break;
            case 6:
                pfs_read_file_states(m->args);
                break;
            case 7:
                pfs_find_and_rw_file(m->args);
                break;
        }
    }
}

void rumble_request_pulses(s32 channel, s32 start_delay, s32 on_time, s32 off_time, s32 steps) {
    if (gContPakStates[channel] == 2) {
        gRumblePulseArgs[channel].channel = channel;
        gRumblePulseArgs[channel].done_queue = NULL;
        gRumblePulseArgs[channel].start_delay = start_delay;
        gRumblePulseArgs[channel].on_time = on_time;
        gRumblePulseArgs[channel].off_time = off_time;
        gRumblePulseArgs[channel].steps = steps;
        gRumbleRequestMesgs[channel].kind = 3;
        gRumbleRequestMesgs[channel].args = &gRumblePulseArgs[channel];
        cont_send_request(&gRumbleRequestMesgs[channel]);
    }
}

void rumble_request_init(s32 channel) {
    gRumbleInitArgs[channel].result = &gRumbleInitResult;
    gRumbleInitArgs[channel].channel = channel;
    gRumbleInitArgs[channel].done_queue = NULL;
    gRumbleRequestMesgs[channel].kind = 2;
    gRumbleRequestMesgs[channel].args = &gRumbleInitArgs[channel];
    cont_send_request(&gRumbleRequestMesgs[channel]);
}

void rumble_request_stop(s32 channel) {
    gRumbleRequestMesgs[channel].kind = 4;
    gRumbleRequestMesgs[channel].args = (void *)channel;
    cont_send_request(&gRumbleRequestMesgs[channel]);
}
