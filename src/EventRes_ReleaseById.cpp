#include "game/motion_set.h"
#include "game/motion_pak.h"
#include "game/event_file.h"
#include "game/event_res.h"
#include "game/game_camera.h"
#include "game/task.h"
#include "game/motion.h"
#include "game/actor_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/event_res_funcs.h"
#include "game/file_funcs.h"
#include "game/libc_funcs.h"
#include "game/motion_pak_funcs.h"
#include "game/sound_funcs.h"
#include "game/tex_bank_funcs.h"

struct A {
    char p0[0x14];
    int id;
    char p18[0x3D8];
    char s3F0[0x80];
    Motion *motion;
    char p474[0xC1];
    unsigned char b535;
    char p536[0x3A6];
    MotionSet *motionSet;
};

extern "C" {
extern GameCamera *g_Camera;
extern int g_Sound;
void EventRes_AddMotionStart(EventRes *, int, int, int, bool);
void Model_RemoveMotion(void *, Motion *);
}

inline int Mid(A *a)
{
    if (a->motion)
        return a->motion->id;
    return -1;
}

inline void Del(Task *&p)
{
    if (p) {
        delete p;
        p = 0;
    }
}

inline void Del2(Task *p)
{
    if (p)
        delete p;
}

void EventRes_ReleaseById(EventRes *eventRes, int id, unsigned char ev)
{
    if (eventRes->camBankCount > 0) {
        g_Camera->camAnim = 0;
        for (int i = 0; i < 10; i++) {
            if (eventRes->camBanks[i].handle && eventRes->camBanks[i].id == id) {
                CamBank_Delete((CamBank *)eventRes->camBanks[i].handle);
                eventRes->camBanks[i].handle = 0;
                eventRes->camBankCount--;
            }
        }
    }
    if (eventRes->soundBankCount > 0) {
        for (int i = 0; i < 20; i++) {
            if (eventRes->soundBanks[i].handle >= 0 && eventRes->soundBanks[i].id == id) {
                Sound_FreeBank((Sound *)g_Sound, eventRes->soundBanks[i].handle);
                eventRes->soundBanks[i].handle = -1;
                eventRes->soundBankCount--;
            }
        }
    }
    if (eventRes->effectFileCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (eventRes->effectFiles[i].data && eventRes->effectFiles[i].id == id) {
                EffectSystem_RemovePack((int)eventRes->effectFiles[i].data);
                File_Free(eventRes->effectFiles[i].data);
                eventRes->effectFiles[i].data = 0;
                eventRes->effectFileCount--;
            }
        }
    }
    if (eventRes->motionCount > 0) {
        for (int i = 0; i < 15; i++) {
            int n = eventRes->motions[i].actorId;
            if (n >= 0 && eventRes->motions[i].id == id) {
                A *a = (A *)Actor_FindById(n);
                if (a && CharaData_Find(a->id)) {
                    int k = eventRes->motions[i].slot;
                    if (ev) {
                        for (int j = 0; j < ((MotionPak *)a->motionSet->paks[k])->count; j++) {
                            if (Mid(a) == ((Motion *)((MotionPak *)a->motionSet->paks[k])->motions)[j].id) {
                                EventRes_AddMotionStart(eventRes, a->id, k, Mid(a), a->b535 != 0);
                                Model_RemoveMotion(a->s3F0, a->motion);
                            }
                        }
                    }
                    MotionPak_Release((MotionPak *)a->motionSet->paks[k]);
                    a->motionSet->paks[k] = 0;
                }
                eventRes->motions[i].actorId = -1;
                eventRes->motions[i].slot = -1;
                eventRes->motions[i].id = -1;
                memset(eventRes->motions[i].name, 0, 0x40);
                eventRes->motionCount--;
            }
        }
    }
    if (eventRes->textureCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (eventRes->textures[i].handle >= 0 && eventRes->textures[i].id == id) {
                TexBank_Free(eventRes->textures[i].handle);
                eventRes->textures[i].handle = -1;
                eventRes->textureCount--;
            }
        }
    }
    if (eventRes->pictureCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (eventRes->pictures[i].bank >= 0 && eventRes->pictures[i].id == id) {
                TexBank_Free(eventRes->pictures[i].bank);
                eventRes->pictures[i].bank = -1;
                eventRes->pictureCount--;
            }
        }
    }
    if (eventRes->modelCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (((Task *)eventRes->models[i].model) && eventRes->models[i].id == id) {
                if (((Task *)eventRes->models[i].model))
                    delete ((Task *)eventRes->models[i].model);
                eventRes->models[i].model = (void *)0;
                eventRes->models[i].f0 = -1;
                eventRes->modelCount--;
            }
        }
    }
    if (eventRes->actorCount > 0) {
        for (int i = 0; i < 7; i++) {
            if (eventRes->actors[i].handle >= 0 && eventRes->actors[i].id == id) {
                A *a = (A *)Actor_FindById(eventRes->actors[i].handle);
                if (a)
                    Chara_ReleaseResources((Actor *)a, 1);
                void *d = CharaData_Find(eventRes->actors[i].handle);
                if (d)
                    CharaData_Free((CharacterData *)d);
                CharaPack_ReleaseByCharaId(eventRes->actors[i].handle);
                eventRes->actors[i].handle = -1;
                eventRes->actorCount--;
            }
        }
    }
    for (int i = 0; i < 15; i++) {
        if (eventRes->paks[i].handle && eventRes->paks[i].id == id) {
            File_Free((void *)eventRes->paks[i].handle);
            eventRes->paks[i].handle = 0;
            eventRes->paks[i].id = -1;
            eventRes->pakCount--;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (eventRes->pakNames[i].id == id) {
            memset(eventRes->pakNames[i].name, 0, 0x80);
            eventRes->pakNames[i].id = -1;
        }
    }
}
