#include "common.h"
#include "game.h"
#include "gmath.h"
#include "musyx.h"

static SND_EMITTER tmp_em; /* the emitter used when none is given */
static START_GROUP startGroup[32];
static u8 startGroupNum; /* groups in use */
static START_LIST startListNum[32];
static u8 startListNumnum; /* nodes in use */
static RUN_LIST runList[32];
static u8 runListNum; /* runList's nodes in use */
static SND_EMITTER *s3dEmitterRoot;
static SND_LISTENER *s3dListenerRoot; /* the listeners' list */

/* Works out how emitter em sounds from every listener: *vol the summed volume, *doppler the doppler ratio,
   and xPan, yPan, zPan the mean direction to it in the listener's space. */
void CalcEmitter(SND_EMITTER *em, f32 *vol, f32 *doppler, f32 *xPan, f32 *yPan, f32 *zPan) {
    Vec3f delta;
    Vec3f vel;
    Vec3f rel;
    Vec3f sum;
    SND_LISTENER *li;
    u32 n;
    f32 dist;
    f32 speed;
    f32 next;
    f32 vd;
    f32 frame = 1.0f / 60.0f;

    *vol = 0.0f;
    *doppler = 1.0f;
    li = s3dListenerRoot;
    n = 0;
    sum.x = sum.y = sum.z = 0.0f;
    while (li != NULL) {
        delta.x = em->pos.x - li->pos.x;
        delta.y = em->pos.y - li->pos.y;
        delta.z = em->pos.z - li->pos.z;
        dist = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
        if (dist <= em->maxDis) {
            vd = dist / em->maxDis;
            *vol += li->vol * (em->minVol + (em->maxVol - em->minVol) *
                              (1.0f - ((1.0f - em->volPush) * vd + em->volPush * vd * vd)));
            if (!(em->flags & EMITTER_SILENT)) {
                if ((em->flags & SND_EMITTER_DOPPLERFX) || (li->flags & SND_LISTENER_DOPPLERFX)) {
                    vel.x = li->dir.x - em->dir.x;
                    vel.y = li->dir.y - em->dir.y;
                    vel.z = li->dir.z - em->dir.z;
                    speed = sqrtf(vel.x * vel.x + vel.y * vel.y + vel.z * vel.z);
                    if (speed > 0.0f) {
                        delta.x = (em->pos.x + em->dir.x * frame) -
                                  (li->pos.x + li->dir.x * frame);
                        delta.y = (em->pos.y + em->dir.y * frame) -
                                  (li->pos.y + li->dir.y * frame);
                        delta.z = (em->pos.z + em->dir.z * frame) -
                                  (li->pos.z + li->dir.z * frame);
                        next = sqrtf(delta.x * delta.x + delta.y * delta.y + delta.z * delta.z);
                        if (next < dist) {
                            *doppler = li->soundSpeed / (li->soundSpeed - speed);
                        } else {
                            *doppler = li->soundSpeed / (li->soundSpeed + speed);
                        }
                    }
                }
                if (dist != 0.0f) {
                    salApplyMatrix(&li->mat, &em->pos, &rel);
                    if (rel.z >= 0.0f) {
                        sum.z += rel.z < li->surroundDisFront ? rel.z / li->surroundDisFront : 1.0;
                    } else {
                        sum.z += -li->surroundDisBack < rel.z ? rel.z / li->surroundDisBack : -1.0;
                    }
                    if (rel.x != 0.0 || rel.y != 0.0 || rel.z != 0.0f) {
                        salNormalizeVector(&rel);
                    }
                    sum.x += rel.x;
                    sum.y += rel.y;
                }
            }
        }
        li = li->next;
        n++;
    }
    if (n != 0) {
        *xPan = sum.x / n;
        *yPan = sum.y / n;
        *zPan = sum.z / n;
    }
}

/* v, or 127 when it is more */
static inline u8 clip127(u8 v) {
    if (v > 0x7F) {
        return 0x7F;
    }
    return v;
}

static inline u16 clip3FFF(u32 v) {
    if (v < 0x4000) {
        return v;
    }
    return 0x3FFF;
}

/* Hands a playing emitter's levels to its voice: the volume (scaled by fade while flags has EMITTER_FADE_IN), the
   pan from xPan, the surround pan from zPan, and the doppler as a value below 0x4000. */
void SetFXParameters(SND_EMITTER *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 doppler) {
    s32 vid = em->vid;

    if (em->flags & EMITTER_FADE_IN) {
        synthFXVolume(vid, clip127(em->fade * vol * 127.0f));
    } else {
        synthFXVolume(vid, clip127(vol * 127.0f));
    }
    snd_synth_send_pan(vid, clip127((xPan + 1.0f) * 64.0f));
    snd_synth_send_surround_pan(vid, clip127((1.0f - zPan) * 64.0f));
    snd_synth_send_doppler(vid, clip3FFF(doppler * 8192.0f));
}

/* Files em under its group (a new one when its id is not there yet) on the group's running list,
   in ascending vol (AddStartingEmitter's twin, without its full-table tests). */
void AddRunningEmitter(SND_EMITTER *em, f32 vol) {
    s32 i;
    RUN_LIST *rl;
    RUN_LIST *lrl;

    for (i = 0; i < startGroupNum; i++) {
        if (em->group == startGroup[i].id) {
            break;
        }
    }
    if (i == startGroupNum) {
        startGroup[i].list = NULL;
        startGroup[i].running = NULL;
        startGroupNum = i + 1;
        startGroup[i].id = em->group;
    }
    lrl = NULL;
    for (rl = startGroup[i].running; rl != NULL; rl = rl->next) {
        if (vol < rl->vol) {
            break;
        }
        lrl = rl;
    }
    if (lrl == NULL) {
        startGroup[i].running = &runList[runListNum];
    } else {
        lrl->next = &runList[runListNum];
    }
    runList[runListNum].next = rl;
    runList[runListNum].em = em;
    runList[runListNum++].vol = vol;
}

/* Files em under its group (a new one when its id is not there yet) in a node of the group's first list,
   after the first node quieter than it, else at the end; 0 when either table is full. */
u8 AddStartingEmitter(SND_EMITTER *em, f32 vol, f32 xPan, f32 yPan, f32 zPan, f32 pitch) {
    s32 i;
    START_LIST *sl;

    for (i = 0; i < startGroupNum; i++) {
        if (em->group == startGroup[i].id) {
            break;
        }
    }
    if (i == startGroupNum) {
        if ((u8)i == 32) {
            return 0;
        }
        startGroup[i].list = NULL;
        startGroup[i].running = 0;
        startGroupNum = i + 1;
        startGroup[i].id = em->group;
    }
    if (startListNumnum == 32) {
        return 0;
    }
    sl = startGroup[i].list;
    if (sl != NULL) {
        while (sl->next != NULL) {
            if (sl->vol < vol) {
                break;
            }
            sl = sl->next;
        }
        startListNum[startListNumnum].next = sl->next;
        sl->next = &startListNum[startListNumnum];
    } else {
        startListNum[startListNumnum].next = NULL;
        startGroup[i].list = &startListNum[startListNumnum];
    }
    startListNum[startListNumnum].em = em;
    startListNum[startListNumnum].pitch = pitch;
    startListNum[startListNumnum].xPan = xPan;
    startListNum[startListNumnum].yPan = yPan;
    startListNum[startListNumnum].zPan = zPan;
    startListNum[startListNumnum++].vol = vol;
    return 1;
}

/* Starts the emitters filed this frame: for each group, each node on its first list plays unless
   the group's second list's head is within 0.08 of it (or within 0.15 for under 20 frames);
   an emitter that gets no handle is dropped unless it may wait (SND_EMITTER_RESTARTABLE). */
void StartContinousEmitters(void) {
    s32 i;
    START_LIST *sl;
    SND_EMITTER *em;
    f32 dv;

    for (i = 0; i < startGroupNum; i++) {
        for (sl = startGroup[i].list; sl != NULL; sl = sl->next) {
            if (startGroup[i].running != NULL) {
                dv = sl->vol - startGroup[i].running->vol;
                if (dv <= 0.08f) {
                    continue;
                }
                if (dv <= 0.15f) {
                    if (++sl->em->VolLevelCnt < 20) {
                        continue;
                    }
                } else {
                    sl->em->VolLevelCnt = 0;
                }
            }
            em = sl->em;
            if ((em->vid = synthFXStart(em->fxid, 0x7F, 0x40)) == -1) {
                if (!(em->flags & SND_EMITTER_RESTARTABLE)) {
                    em->flags = (em->flags | EMITTER_REMOVE) & ~EMITTER_WAITING;
                }
                continue;
            }
            em->fade = 0.0f;
            em->flags |= EMITTER_FADE_IN;
            SetFXParameters(em, sl->vol, sl->xPan, sl->yPan, sl->zPan, sl->pitch);
            em->flags &= ~EMITTER_WAITING;
            if (startGroup[i].running != NULL) {
                startGroup[i].running = startGroup[i].running->next;
            }
        }
    }
}

void s3dHandle(void) {
    f32 vol;
    f32 pitch;
    f32 xPan;
    f32 yPan;
    f32 zPan;
    SND_EMITTER *em = s3dEmitterRoot;
    SND_EMITTER *nem;

    startGroupNum = 0;
    startListNumnum = 0;
    runListNum = 0;
    while (em != NULL) {
        nem = em->next;
        if (em->flags & EMITTER_REMOVE) {
            if (nem != NULL) {
                nem->prev = em->prev;
            }
            if (em->prev != NULL) {
                *em->prev = em->next;
            } else {
                s3dEmitterRoot = em->next;
            }
            em->flags = (u16)em->flags;
            if (em->vid != -1) {
                synthSendKeyOff(em->vid);
            }
        } else {
            if (em->flags & (SND_EMITTER_CONTINUOUS | EMITTER_WAITING)) {
                CalcEmitter(em, &vol, &pitch, &xPan, &yPan, &zPan);
            }
            if (!(em->flags & EMITTER_SILENT)) {
                if (em->flags & EMITTER_WAITING) {
                    if (vol == 0.0f && (em->flags & SND_EMITTER_PAUSABLE)) {
                        em->flags = (em->flags | EMITTER_SILENT) & ~EMITTER_WAITING;
                    } else if (em->flags & SND_EMITTER_CONTINUOUS) {
                        if (AddStartingEmitter(em, vol, xPan, yPan, zPan, pitch)) {
                            goto next;
                        }
                    } else if ((em->vid = synthFXStart(em->fxid, 0x7F, 0x40)) == -1) {
                        if (em->flags & SND_EMITTER_RESTARTABLE) {
                            goto next;
                        }
                        em->flags = (em->flags | EMITTER_REMOVE) & ~EMITTER_WAITING;
                    }
                } else if ((em->vid = sndFXCheck(em->vid)) == -1) {
                    if (em->flags & SND_EMITTER_RESTARTABLE) {
                        em->flags |= EMITTER_WAITING;
                    } else {
                        em->flags |= EMITTER_REMOVE;
                    }
                }
                if (em->vid != -1) {
                    if (em->flags & SND_EMITTER_CONTINUOUS) {
                        AddRunningEmitter(em, vol);
                    }
                    if (vol == 0.0f && (em->flags & SND_EMITTER_PAUSABLE)) {
                        synthSendKeyOff(em->vid);
                        em->vid = -1;
                        if (em->flags & SND_EMITTER_RESTARTABLE) {
                            em->flags |= EMITTER_SILENT;
                        } else {
                            em->flags |= EMITTER_REMOVE;
                        }
                    } else {
                        SetFXParameters(em, vol, xPan, yPan, zPan, pitch);
                    }
                }
                if (em->flags & EMITTER_FADE_IN) {
                    em->fade += 0.3f;
                    if (em->fade >= 1.0f) {
                        em->flags &= ~EMITTER_FADE_IN;
                    }
                }
            } else if (vol != 0.0f) {
                em->flags = (em->flags & ~EMITTER_SILENT) | EMITTER_WAITING;
            }
        }
    next:
        em = nem;
    }
    StartContinousEmitters();
}

/* Adds listener li to s3dListenerRoot's list and sets it as sndUpdateListener does, with three more
   values (surroundDisFront, surroundDisBack, soundSpeed) and its flags. 0 when sound is off. */
s32 sndAddListener(SND_LISTENER *li, Vec3f *pos, Vec3f *dir, Vec3f *heading,
                         Vec3f *up, f32 front_sur, f32 back_sur, f32 soundSpeed, s32 flags, u8 vol) {
    MtxF34 mat;

    if (sndActive != 0) {
        hwDisableIrq();
        li->next = s3dListenerRoot;
        if (s3dListenerRoot != NULL) {
            s3dListenerRoot->prev = &li->next;
        }
        li->prev = NULL;
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up.x = -up->x;
        li->up.y = -up->y;
        li->up.z = -up->z;
        li->surroundDisFront = front_sur;
        li->surroundDisBack = back_sur;
        li->soundSpeed = soundSpeed;
        s3dListenerRoot = li;
        salCrossProduct(&li->right, &li->up, &li->heading);
        mat.m[0][0] = li->right.x;
        mat.m[1][0] = li->right.y;
        mat.m[2][0] = li->right.z;
        mat.m[0][1] = li->up.x;
        mat.m[1][1] = li->up.y;
        mat.m[2][1] = li->up.z;
        mat.m[0][2] = li->heading.x;
        mat.m[1][2] = li->heading.y;
        mat.m[2][2] = li->heading.z;
        mat.t.x = li->pos.x;
        mat.t.y = li->pos.y;
        mat.t.z = li->pos.z;
        salInvertMatrix(&li->mat, &mat);
        li->flags = flags;
        li->vol = vol / 127.0f;
        hwEnableIrq();
        return 1;
    }
    return 0;
}

/* Sets listener li: pos, dir and heading copied, up the given vector negated, right = up x heading, the
   matrix whose columns are right, up and heading (with the position) inverted into mat, and the
   volume (vol / 127). 0 when sound is off. */
s32 sndUpdateListener(SND_LISTENER *li, Vec3f *pos, Vec3f *dir, Vec3f *heading,
                         Vec3f *up, u8 vol) {
    MtxF34 mat;
    s32 ret;

    if (sndActive == 0) {
        ret = 0;
    } else {
        hwDisableIrq();
        li->pos = *pos;
        li->dir = *dir;
        li->heading = *heading;
        li->up.x = -up->x;
        li->up.y = -up->y;
        li->up.z = -up->z;
        salCrossProduct(&li->right, &li->up, &li->heading);
        mat.m[0][0] = li->right.x;
        mat.m[1][0] = li->right.y;
        mat.m[2][0] = li->right.z;
        mat.m[0][1] = li->up.x;
        mat.m[1][1] = li->up.y;
        mat.m[2][1] = li->up.z;
        mat.m[0][2] = li->heading.x;
        mat.m[1][2] = li->heading.y;
        mat.m[2][2] = li->heading.z;
        mat.t.x = li->pos.x;
        mat.t.y = li->pos.y;
        mat.t.z = li->pos.z;
        salInvertMatrix(&li->mat, &mat);
        li->vol = vol / 127.0f;
        hwEnableIrq();
        ret = 1;
    }
    return ret;
}

s32 sndRemoveListener(SND_LISTENER *li) {
    if (sndActive != 0) {
        hwDisableIrq();
        if (li->next != NULL) {
            li->next->prev = li->prev;
        }
        if (li->prev != NULL) {
            *li->prev = li->next;
        } else {
            s3dListenerRoot = li->next;
        }
        hwEnableIrq();
        return 1;
    }
    return 0;
}

s32 sndCheckEmitter(SndEmitterFlagsView *em) {
    if (sndActive != 0) {
        return em->flags & EMITTER_VIEW_LISTED;
    }
    return 0;
}

s32 sndEmitterVoiceID(SND_EMITTER *em) {
    s32 ret;

    ret = -1;
    if (sndActive != 0) {
        hwDisableIrq();
        if (em->flags & EMITTER_LISTED) {
            ret = em->vid;
        }
        hwEnableIrq();
    }
    return ret;
}

/* Fills em (or tmp_em when em_buffer is NULL) with a sound's place, direction, range, flags, id, group and two volumes
   (/ 127). Without a buffer the sound starts at once and its handle comes back; a given buffer joins s3dEmitterRoot's
   list instead. -1 when nothing started. */
static inline s32 AddEmitter(SND_EMITTER *em_buffer, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, s32 flags, u16 fxid,
                             u32 groupid, u8 maxVol, u8 minVol) {
    SND_EMITTER *em;
    f32 cvol;
    f32 pitch;
    f32 xPan;
    f32 yPan;
    f32 zPan;

    hwDisableIrq();
    em = em_buffer;
    if (em == NULL) {
        em = &tmp_em;
    }
    em->flags = flags;
    em->pos = *pos;
    em->dir = *dir;
    em->maxDis = maxDis;
    em->fxid = fxid;
    em->volPush = comp;
    em->group = groupid;
    em->maxVol = maxVol / 127.0f;
    em->minVol = minVol / 127.0f;
    if (em_buffer == NULL) {
        CalcEmitter(em, &cvol, &pitch, &xPan, &yPan, &zPan);
        if (cvol != 0.0f) {
            if ((em->vid = sndFXStart(em->fxid, 0x7F, 0x40)) != -1) {
                SetFXParameters(em, cvol, xPan, yPan, zPan, pitch);
                hwEnableIrq();
                return em->vid;
            }
        }
    } else {
        em->next = s3dEmitterRoot;
        if (s3dEmitterRoot != NULL) {
            s3dEmitterRoot->prev = &em->next;
        }
        em->vid = -1;
        s3dEmitterRoot = em;
        em->prev = NULL;
        em->VolLevelCnt = 0;
        em->flags |= EMITTER_LISTED | EMITTER_WAITING;
    }
    hwEnableIrq();
    return -1;
}

/* sndAddEmitterEx with the group taken from the sound id: fxid | 0x80000000. */
s32 sndAddEmitter(SND_EMITTER *em_buffer, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, s32 flags, u16 fxid, u8 maxVol,
                  u8 minVol) {
    if (sndActive != 0) {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, fxid | 0x80000000, maxVol, minVol);
    }
    return -1;
}

/* An emitter with a group of its own. */
s32 sndAddEmitterEx(SND_EMITTER *em_buffer, Vec3f *pos, Vec3f *dir, f32 maxDis, f32 comp, s32 flags, u16 fxid,
                    u16 groupid, u8 maxVol, u8 minVol) {
    if (sndActive != 0) {
        return AddEmitter(em_buffer, pos, dir, maxDis, comp, flags, fxid, groupid, maxVol, minVol);
    }
    return -1;
}

s32 sndRemoveEmitter(SND_EMITTER *em) {
    s32 vid;

    if (sndActive != 0) {
        hwDisableIrq();
        if (em->next != NULL) {
            em->next->prev = em->prev;
        }
        if (em->prev != NULL) {
            *em->prev = em->next;
        } else {
            s3dEmitterRoot = em->next;
        }
        vid = em->vid;
        em->flags &= EMITTER_CALLER_MASK;
        if (vid != -1) {
            synthSendKeyOff(vid);
        }
        hwEnableIrq();
        return 1;
    }
    return 0;
}

/* Sets emitter em's position, velocity and volume (maxVol / 127), and lowers minVol to that when it is above;
   0 when sound is off. */
s32 sndUpdateEmitter(SND_EMITTER *em, Vec3f *pos, Vec3f *dir, u8 maxVol) {
    f32 f;

    if (sndActive != 0) {
        hwDisableIrq();
        f = maxVol / 127.0f;
        em->pos = *pos;
        em->dir = *dir;
        em->maxVol = f;
        if (f < em->minVol) {
            em->minVol = f;
        }
        hwEnableIrq();
        return 1;
    }
    return 0;
}

/* Unlinks every emitter on the s3dEmitterRoot list and keys off its sound (while sound is on). */
void s3dKillAllEmitter(void) {
    SND_EMITTER *em = s3dEmitterRoot;
    SND_EMITTER *nem;

    while (em != NULL) {
        nem = em->next;
        if (sndActive != 0) {
            hwDisableIrq();
            if (em->next != NULL) {
                em->next->prev = em->prev;
            }
            if (em->prev != NULL) {
                *em->prev = em->next;
            } else {
                s3dEmitterRoot = em->next;
            }
            em->flags = (u16)em->flags;
            if (em->vid != -1) {
                synthSendKeyOff(em->vid);
            }
            hwEnableIrq();
        }
        em = nem;
    }
}

void s3dInit(void) {
    s3dEmitterRoot = NULL;
    s3dListenerRoot = NULL;
}

void s3dExit(void) {

}
