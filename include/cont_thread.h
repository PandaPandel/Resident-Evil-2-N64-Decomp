#ifndef CONT_THREAD_H
#define CONT_THREAD_H

#include "common.h"
#include "boot_api.h"

/* The controller thread (cont_thread.cpp): it alone talks to the controllers and their paks. The game sends it a
   ContRequest, and most kinds answer with a message on the queue the request names. */

typedef struct ContRequest {
    /* 0x0 */ s32 kind; /* 1: ContReadRequest, 2 and 5: PakInitRequest (rumble, memory), 3 and 8: RumblePulseRequest,
                           4: stop the rumble (args is the channel), 6: PakStatesRequest, 7: PakFileRequest */
    /* 0x4 */ void *args;
} ContRequest;

/* Reads the controllers. */
typedef struct ContReadRequest {
    /* 0x0 */ OSMesg done_msg;
    /* 0x4 */ OSMesgQueue *done_queue;
} ContReadRequest;

/* Sets up a rumble or memory pak. */
typedef struct PakInitRequest {
    /* 0x0 */ s32 channel; /* index into gContPfs and gContPakStates */
    /* 0x4 */ u32 *result;
    /* 0x8 */ OSMesgQueue *done_queue; /* rumble: may be NULL */
} PakInitRequest;

/* Runs the motor: on_time and off_time in turn. Kind 3 starts it, and the thread sends itself kind 8 for each step. */
typedef struct RumblePulseRequest {
    /* 0x00 */ s32 channel; /* index into gContPfs and gContPakStates */
    /* 0x04 */ u32 start_delay;
    /* 0x08 */ u32 on_time;
    /* 0x0C */ u32 off_time;
    /* 0x10 */ s32 steps; /* steps left */
    /* 0x14 */ OSMesgQueue *done_queue; /* or NULL */
} RumblePulseRequest;

/* Reads the state of a memory pak's 16 notes. */
typedef struct PakStatesRequest {
    /* 0x000 */ s32 port; /* index into gContPfs and gContPakStates */
    /* 0x004 */ u32 *state; /* receives the result */
    /* 0x008 */ s32 state_errors[16]; /* per note: 0 when states[i] holds a note */
    /* 0x048 */ OSPfsState states[16];
    /* 0x248 */ OSMesgQueue *queue;
} PakStatesRequest;

/* Finds (or creates) a note of a memory pak and reads or writes it. */
typedef struct PakFileRequest {
    /* 0x00 */ s32 port; /* index into gContPfs */
    /* 0x04 */ u32 *state; /* receives the result */
    /* 0x08 */ s32 offset;
    /* 0x0C */ s32 rw_flag; /* 0: read; 1: write, and create the note if it is missing */
    /* 0x10 */ s32 file_no; /* receives the note's number */
    /* 0x14 */ s32 size;
    /* 0x18 */ u32 game;
    /* 0x1C */ u16 company;
    /* 0x1E */ u8 ext[4];
    /* 0x22 */ u8 name[16];
    /* 0x34 */ u8 *buf;
    /* 0x38 */ OSMesgQueue *queue;
} PakFileRequest;

void cont_thread_main(void *arg);
void cont_send_request(ContRequest *request);
void rumble_request_init(s32 channel);
void rumble_request_pulses(s32 channel, s32 start_delay, s32 on_time, s32 off_time, s32 steps);
void rumble_request_stop(s32 channel);

#endif
