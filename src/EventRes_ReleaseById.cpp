#include "game/motion_pak.h"
#include "game/event_file.h"
#include "game/event_res.h"
#include "game/game_camera.h"
#include "game/task.h"
extern "C" void File_Free(void *);
struct Id { int f0, f4; };

struct T8 { int f0, f4; MotionPak **f8; };
struct A { char p0[0x14]; int f14; char p18[0x3D8]; char s3F0[0x80]; Id *f470; char p474[0xC1]; unsigned char b535; char p536[0x3A6]; T8 *f8DC; };

extern "C" { extern GameCamera *g_Camera; extern int g_Sound; void CamBank_Delete(int); void Sound_FreeBank(int, int); void EffectSystem_RemovePack(void *); void File_Free(void *); A *Actor_FindById(int); void *CharaData_Find(int); void EventRes_AddEntry(EventRes *, int, int, int, bool); void Model_RemoveMotion(void *, Id *); void MotionPak_Release(MotionPak *); void *memset(void *, int, unsigned); void TexBank_Free(int); void Chara_ReleaseResources(A *, int); void CharaData_Free(void *); void CharaPack_ReleaseByCharaId(int); }
inline int Mid(A *a) { if (a->f470) return a->f470->f4; return -1; }
inline void Del(Task *&p) { if (p) { delete p; p = 0; } }
inline void Del2(Task *p) { if (p) delete p; }
extern "C" void EventRes_ReleaseById(EventRes *r, int id, unsigned char ev)
{
    if (r->f2CEC > 0) {
        g_Camera->f55C = 0;
        for (int i = 0; i < 10; i++) {
            if (r->f2B40[i].handle && r->f2B40[i].id == id) {
                CamBank_Delete(r->f2B40[i].handle);
                r->f2B40[i].handle = 0;
                r->f2CEC--;
            }
        }
    }
    if (r->camBankCount > 0) {
        for (int i = 0; i < 20; i++) {
            if (r->camBanks[i].handle >= 0 && r->camBanks[i].id == id) {
                Sound_FreeBank(g_Sound, r->camBanks[i].handle);
                r->camBanks[i].handle = -1;
                r->camBankCount--;
            }
        }
    }
    if (r->motionPakCount > 0) {
        for (int i = 0; i < 15; i++) {
            if (r->motionPaks[i].data && r->motionPaks[i].id == id) {
                EffectSystem_RemovePack(r->motionPaks[i].data);
                File_Free(r->motionPaks[i].data);
                r->motionPaks[i].data = 0;
                r->motionPakCount--;
            }
        }
    }
    if (r->pictureCount > 0) {
        for (int i = 0; i < 15; i++) {
            int n = r->pictures[i].f4;
            if (n >= 0 && r->pictures[i].id == id) {
                A *a = Actor_FindById(n);
                if (a && CharaData_Find(a->f14)) {
                    int k = r->pictures[i].f0;
                    if (ev) {
                        for (int j = 0; j < a->f8DC->f8[k]->count; j++) {
                            if (Mid(a) == ((Id *)a->f8DC->f8[k]->motions)[j].f4) {
                                EventRes_AddEntry(r, a->f14, k, Mid(a), a->b535 != 0);
                                Model_RemoveMotion(a->s3F0, a->f470);
                            }
                        }
                    }
                    MotionPak_Release(a->f8DC->f8[k]);
                    a->f8DC->f8[k] = 0;
                }
                r->pictures[i].f4 = -1;
                r->pictures[i].f0 = -1;
                r->pictures[i].id = -1;
                memset(r->pictures[i].name, 0, 0x40);
                r->pictureCount--;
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
    if (r->textureBankCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (r->textureBanks[i].bank >= 0 && r->textureBanks[i].id == id) {
                TexBank_Free(r->textureBanks[i].bank);
                r->textureBanks[i].bank = -1;
                r->textureBankCount--;
            }
        }
    }
    if (r->modelCount > 0) {
        for (int i = 0; i < 10; i++) {
            if (((Task *)r->models[i].model) && r->models[i].id == id) {
                if (((Task *)r->models[i].model)) delete ((Task *)r->models[i].model);
                r->models[i].model = (void *)0;
                r->models[i].f0 = -1;
                r->modelCount--;
            }
        }
    }
    if (r->actorCount > 0) {
        for (int i = 0; i < 7; i++) {
            if (r->actors[i].handle >= 0 && r->actors[i].id == id) {
                A *a = Actor_FindById(r->actors[i].handle);
                if (a) Chara_ReleaseResources(a, 1);
                void *d = CharaData_Find(r->actors[i].handle);
                if (d) CharaData_Free(d);
                CharaPack_ReleaseByCharaId(r->actors[i].handle);
                r->actors[i].handle = -1;
                r->actorCount--;
            }
        }
    }
    for (int i = 0; i < 15; i++) {
        if (r->handles[i].handle && r->handles[i].id == id) {
            File_Free((void *)r->handles[i].handle);
            r->handles[i].handle = 0;
            r->handles[i].id = -1;
            r->handleCount--;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (r->memories[i].id == id) {
            memset(r->memories[i].name, 0, 0x80);
            r->memories[i].id = -1;
        }
    }
}
