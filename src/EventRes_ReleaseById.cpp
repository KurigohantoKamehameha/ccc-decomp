#include "game/task.h"
extern "C" void File_Free(void *);
struct Id { int f0, f4; };
struct X { int f0; Id *f4; int f8; };
struct T8 { int f0, f4; X **f8; };
struct A { char p0[0x14]; int f14; char p18[0x3F0 - 0x18]; char s3F0[0x80]; Id *f470; char p474[0x535 - 0x474]; unsigned char b535; char p536[0x8DC - 0x536]; T8 *f8DC; };
struct Pair { int v, id; };
struct Mem { char b[0x80]; int id; };
struct Tex { int v; char p[0x5C]; int id; char q[0xC]; };
struct Fil { int k; void *p; int id; };
struct Ob { int k; Task *p; int id; };
struct An { int k, a; char m[0x40]; int id; };
struct R { char p0[0x17E8]; Mem mem[15]; Pair file[15]; Pair bank[20]; Pair tex[15]; char p2134[0xC]; Tex tx[10]; Fil fil[15]; Ob ob[10]; An an[15]; Pair eff[10]; Pair act[7]; char p2BC8[0x2CD0 - 0x2BC8]; int nFile, nBank, nTex, nTx, nFil, nOb, nAn, nEff, nAct; };
struct G { char p[0x55C]; int f55C; };
extern "C" { extern G *g_Camera; extern int g_Sound; void CamBank_Delete(int); void Sound_FreeBank(int, int); void EffectSystem_RemovePack(void *); void File_Free(void *); A *Actor_FindById(int); void *CharaData_Find(int); void EventRes_AddEntry(R *, int, int, int, bool); void Model_RemoveMotion(void *, Id *); void MotionPak_Release(X *); void *memset(void *, int, unsigned); void TexBank_Free(int); void Chara_ReleaseResources(A *, int); void CharaData_Free(void *); void CharaPack_ReleaseByCharaId(int); }
inline int Mid(A *a) { if (a->f470) return a->f470->f4; return -1; }
inline void Del(Task *&p) { if (p) { delete p; p = 0; } }
inline void Del2(Task *p) { if (p) delete p; }
extern "C" void EventRes_ReleaseById(R *r, int id, unsigned char ev)
{
    if (r->nEff > 0) {
        g_Camera->f55C = 0;
        for (int i = 0; i < 10; i++) {
            if (r->eff[i].v && r->eff[i].id == id) {
                CamBank_Delete(r->eff[i].v);
                r->eff[i].v = 0;
                r->nEff--;
            }
        }
    }
    if (r->nBank > 0) {
        for (int i = 0; i < 20; i++) {
            if (r->bank[i].v >= 0 && r->bank[i].id == id) {
                Sound_FreeBank(g_Sound, r->bank[i].v);
                r->bank[i].v = -1;
                r->nBank--;
            }
        }
    }
    if (r->nFil > 0) {
        for (int i = 0; i < 15; i++) {
            if (r->fil[i].p && r->fil[i].id == id) {
                EffectSystem_RemovePack(r->fil[i].p);
                File_Free(r->fil[i].p);
                r->fil[i].p = 0;
                r->nFil--;
            }
        }
    }
    if (r->nAn > 0) {
        for (int i = 0; i < 15; i++) {
            int n = r->an[i].a;
            if (n >= 0 && r->an[i].id == id) {
                A *a = Actor_FindById(n);
                if (a && CharaData_Find(a->f14)) {
                    int k = r->an[i].k;
                    if (ev) {
                        for (int j = 0; j < a->f8DC->f8[k]->f8; j++) {
                            if (Mid(a) == a->f8DC->f8[k]->f4[j].f4) {
                                EventRes_AddEntry(r, a->f14, k, Mid(a), a->b535 != 0);
                                Model_RemoveMotion(a->s3F0, a->f470);
                            }
                        }
                    }
                    MotionPak_Release(a->f8DC->f8[k]);
                    a->f8DC->f8[k] = 0;
                }
                r->an[i].a = -1;
                r->an[i].k = -1;
                r->an[i].id = -1;
                memset(r->an[i].m, 0, 0x40);
                r->nAn--;
            }
        }
    }
    if (r->nTex > 0) {
        for (int i = 0; i < 15; i++) {
            if (r->tex[i].v >= 0 && r->tex[i].id == id) {
                TexBank_Free(r->tex[i].v);
                r->tex[i].v = -1;
                r->nTex--;
            }
        }
    }
    if (r->nTx > 0) {
        for (int i = 0; i < 10; i++) {
            if (r->tx[i].v >= 0 && r->tx[i].id == id) {
                TexBank_Free(r->tx[i].v);
                r->tx[i].v = -1;
                r->nTx--;
            }
        }
    }
    if (r->nOb > 0) {
        for (int i = 0; i < 10; i++) {
            if (r->ob[i].p && r->ob[i].id == id) {
                if (r->ob[i].p) delete r->ob[i].p;
                r->ob[i].p = 0;
                r->ob[i].k = -1;
                r->nOb--;
            }
        }
    }
    if (r->nAct > 0) {
        for (int i = 0; i < 7; i++) {
            if (r->act[i].v >= 0 && r->act[i].id == id) {
                A *a = Actor_FindById(r->act[i].v);
                if (a) Chara_ReleaseResources(a, 1);
                void *d = CharaData_Find(r->act[i].v);
                if (d) CharaData_Free(d);
                CharaPack_ReleaseByCharaId(r->act[i].v);
                r->act[i].v = -1;
                r->nAct--;
            }
        }
    }
    for (int i = 0; i < 15; i++) {
        if (r->file[i].v && r->file[i].id == id) {
            File_Free((void *)r->file[i].v);
            r->file[i].v = 0;
            r->file[i].id = -1;
            r->nFile--;
        }
    }
    for (int i = 0; i < 15; i++) {
        if (r->mem[i].id == id) {
            memset(r->mem[i].b, 0, 0x80);
            r->mem[i].id = -1;
        }
    }
}
