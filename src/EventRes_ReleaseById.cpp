#include "game/motion_set.h"
#include "game/motion_pak.h"
#include "game/event_file.h"
#include "game/event_res.h"
#include "game/game_camera.h"
#include "game/task.h"
#include "game/motion.h"
#include "game/actor_funcs.h"
extern "C" void File_Free(void *);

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
void CamBank_Delete(int);
void Sound_FreeBank(int, int);
void EffectSystem_RemovePack(void *);
void File_Free(void *);
void *CharaData_Find(int);
void EventRes_AddMotionStart(EventRes *, int, int, int, bool);
void Model_RemoveMotion(void *, Motion *);
void MotionPak_Release(MotionPak *);
void *memset(void *, int, unsigned);
void TexBank_Free(int);
void Chara_ReleaseResources(A *, int);
void CharaData_Free(void *);
void CharaPack_ReleaseByCharaId(int);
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

extern "C" void EventRes_ReleaseById(EventRes *r, int id, unsigned char ev)
{
    if (r->camBankCount > 0) {
        g_Camera->camAnim = 0;
        for (int i = 0; i < 10; i++) {
            if (r->camBanks[i].handle && r->camBanks[i].id == id) {
                CamBank_Delete(r->camBanks[i].handle);
                r->camBanks[i].handle = 0;
                r->camBankCount--;
            }
        }
    }
    if (r->soundBankCount > 0) {
        for (int i = 0; i < 20; i++) {
            if (r->soundBanks[i].handle >= 0 && r->soundBanks[i].id == id) {
                Sound_FreeBank(g_Sound, r->soundBanks[i].handle);
                r->soundBanks[i].handle = -1;
                r->soundBankCount--;
            }
        }
    }
    if (r->effectFileCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (r->effectFiles[i].data && r->effectFiles[i].id == id) {
                EffectSystem_RemovePack(r->effectFiles[i].data);
                File_Free(r->effectFiles[i].data);
                r->effectFiles[i].data = 0;
                r->effectFileCount--;
            }
        }
    }
    if (r->motionCount > 0) {
        for (int i = 0; i < 15; i++) {
            int n = r->motions[i].actorId;
            if (n >= 0 && r->motions[i].id == id) {
                A *a = (A *)Actor_FindById(n);
                if (a && CharaData_Find(a->id)) {
                    int k = r->motions[i].slot;
                    if (ev) {
                        for (int j = 0; j < ((MotionPak *)a->motionSet->paks[k])->count; j++) {
                            if (Mid(a) == ((Motion *)((MotionPak *)a->motionSet->paks[k])->motions)[j].id) {
                                EventRes_AddMotionStart(r, a->id, k, Mid(a), a->b535 != 0);
                                Model_RemoveMotion(a->s3F0, a->motion);
                            }
                        }
                    }
                    MotionPak_Release((MotionPak *)a->motionSet->paks[k]);
                    a->motionSet->paks[k] = 0;
                }
                r->motions[i].actorId = -1;
                r->motions[i].slot = -1;
                r->motions[i].id = -1;
                memset(r->motions[i].name, 0, 0x40);
                r->motionCount--;
            }
        }
    }
    if (r->textureCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (r->textures[i].handle >= 0 && r->textures[i].id == id) {
                TexBank_Free(r->textures[i].handle);
                r->textures[i].handle = -1;
                r->textureCount--;
            }
        }
    }
    if (r->pictureCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (r->pictures[i].bank >= 0 && r->pictures[i].id == id) {
                TexBank_Free(r->pictures[i].bank);
                r->pictures[i].bank = -1;
                r->pictureCount--;
            }
        }
    }
    if (r->modelCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (((Task *)r->models[i].model) && r->models[i].id == id) {
                if (((Task *)r->models[i].model))
                    delete ((Task *)r->models[i].model);
                r->models[i].model = (void *)0;
                r->models[i].f0 = -1;
                r->modelCount--;
            }
        }
    }
    if (r->actorCount > 0) {
        for (int i = 0; i < 7; i++) {
            if (r->actors[i].handle >= 0 && r->actors[i].id == id) {
                A *a = (A *)Actor_FindById(r->actors[i].handle);
                if (a)
                    Chara_ReleaseResources(a, 1);
                void *d = CharaData_Find(r->actors[i].handle);
                if (d)
                    CharaData_Free(d);
                CharaPack_ReleaseByCharaId(r->actors[i].handle);
                r->actors[i].handle = -1;
                r->actorCount--;
            }
        }
    }
    for (int i = 0; i < 15; i++) {
        if (r->paks[i].handle && r->paks[i].id == id) {
            File_Free((void *)r->paks[i].handle);
            r->paks[i].handle = 0;
            r->paks[i].id = -1;
            r->pakCount--;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (r->pakNames[i].id == id) {
            memset(r->pakNames[i].name, 0, 0x80);
            r->pakNames[i].id = -1;
        }
    }
}
