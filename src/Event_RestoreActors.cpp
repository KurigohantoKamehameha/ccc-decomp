#include "game/vec.h"
#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/chara_pack_entry.h"
struct Event;

struct E {
    int id, lv, who;

    E() {}

    E(int a, int b, int c) : id(a), lv(b), who(c) {}
};

struct Q {
    char p[8];
    E e[10];
    int n;
    unsigned char keepActorsVisible;
};

extern "C" {
int CharaParam_FindIndex(int);
int Chara_GetLevel(Actor *);
void Chara_ReleaseResources(Actor *, unsigned char);
int CharaData_Find(int);
void CharaData_Free(int);
void Var_Set(int, int);
unsigned char CharaPack_GetAltData(int);
void CharaPack_ResetBySecondaryId(int);
void CharaPack_Spawn(int, int, int, int, int, int, unsigned char, void *, int, int, int, int, int, int, unsigned char,
    unsigned char, unsigned char, unsigned char, unsigned char);
const char *Chara_GetSlot(int);
CharaPackInfo *CharaPack_FindByCharaId(int);
void CharaPack_Release2ByCharaId(int);
}

extern "C" void Event_RestoreActors(Event *event)
{
    for (int i = 0; i < ((Q *)event)->n; i++) {
        int who = ((Q *)event)->e[i].who;
        int lv = ((Q *)event)->e[i].lv;
        Actor *a = Actor_FindById(((Q *)event)->e[i].id);
        if (a) {
            Vec3WA pos, rot;
            int s = a->scriptEntry;
            int f18 = a->group;
            int k = a->kind;
            int id = a->id;
            int f24 = a->linkId;
            int n = CharaParam_FindIndex(id);
            int m = Chara_GetLevel(a);
            Vec3WA *p = Actor_BackupPos(a);
            if (p)
                pos = *p;
            Vec3WA *r = (Vec3WA *)Actor_GetRotation(a);
            if (r)
                rot = *r;
            unsigned char b = a->async;
            int x = -1;
            char *w = 0;
            Chara_ReleaseResources(a, 1);
            int h = CharaData_Find(id);
            if (h)
                CharaData_Free(h);
            if (k == 0) {
                w = ((char *)&g_Save.masterId);
                Var_Set(0x12, who);
                x = 0;
            } else if (k == 1) {
                w = ((char *)&g_Save.servantParam);
                Var_Set(0x13, who);
                x = 1;
            } else if (k == 2)
                x = 2;
            else if (k == 3)
                x = 3;
            else if (k >= 4)
                x = 4;
            if (lv < 1)
                lv = 1;
            else if (lv >= 5)
                lv = 4;
            unsigned char g = CharaPack_GetAltData(id);
            CharaPack_ResetBySecondaryId(id);
            CharaPack_Spawn(f18, k, id, x, f24, n, 1, w, m, 0, who, lv, -1, 0, 0, g, 0, 0, b);
            a = Actor_FindById(((Q *)event)->e[i].id);
            if (a) {
                a->scriptEntry = s;
                Actor_SetPosVec(a, &pos);
                Actor_SetRotationVec(a, &rot);
                if (!((Q *)event)->keepActorsVisible)
                    Actor_ShowByName(Chara_GetSlot(((Q *)event)->e[i].id), 0);
            }
        } else {
            CharaPackInfo *t = CharaPack_FindByCharaId(((Q *)event)->e[i].id);
            if (t) {
                t->costume = who;
                t->variant = lv;
                CharaPack_Release2ByCharaId(((Q *)event)->e[i].id);
            }
        }
        ((Q *)event)->e[i] = E(-1, 0, -1);
    }
    ((Q *)event)->n = 0;
}
