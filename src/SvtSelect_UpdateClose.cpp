#include "game/save.h"
#include "game/layout.h"
extern "C" {
struct S {
    char p[0x50];
    Layout lay;
    char seq[0x10];
    int state, sel;
};

struct H {
    S *p;

    H(S *q) : p(q) {}
};

struct T {
    int flags[2];
    int items[2][2];
};

struct Item {
    int a, b;
};

extern const char SvtSelect_UpdateMain_method[1], SvtSelect_Unload_method[1];
void Layout_PlayMotion(Layout *, int, int, int);
int Layout_IsMotionStop(Layout *);
void SvtSelect_SetPhase(void *, int);
void SvtSelect_SetState(void *, const char *, int);
int CharaParam_FindIndex(int);
void ServantParam_Copy(void *, int, int);
int Var_Get(int);
void Var_Set(int, int);
void Save_RecalcParams(int);
int Level_GetNextExp(int);
void Save_FillMasterMp(void);
void Save_FillServantHpMp(void);
int Flag_Get(int);
Item *Item_Find(int, int);
void Inventory_SetCount(int, int, int);

inline int Level(int r)
{
    if (r == 0x11 && Var_Get(0x5B) > 0)
        return Var_Get(0x5B);
    if (r == 0x12 && Var_Get(0x5C) > 0)
        return Var_Get(0x5C);
    if (r == 0x13 && Var_Get(0x5D) > 0)
        return Var_Get(0x5D);
    if (r == 0x14 && Var_Get(0x5E) > 0)
        return Var_Get(0x5E);
    return 0;
}

void SvtSelect_UpdateClose(void *sArg)
{
    S *s = (S *)sArg;
    T t;
    switch (s->state) {
    case 0:
        int r = -1;
        int *psel = &s->sel;
        switch (*psel) {
        case 0:
            Layout_PlayMotion(&s->lay, 9, 1, 0);
            r = 0x11;
            break;
        case 1:
            Layout_PlayMotion(&s->lay, 10, 1, 0);
            r = 0x12;
            break;
        case 2:
            Layout_PlayMotion(&s->lay, 11, 1, 0);
            r = 0x13;
            break;
        case 3:
            Layout_PlayMotion(&s->lay, 12, 1, 0);
            r = 0x14;
            break;
        }
        if (r != -1) {
            g_Save.servantId = r;
            g_Save.servantCostume = 0;
            g_Save.chosenServantId = r;
            g_Save.chosenServantCostume = 0;
            ServantParam_Copy(g_Save.servantParam, CharaParam_FindIndex(r), g_Save.servantLevel);
            Var_Set(0x15, r);
            int lv = 0;
            if (r == 0x11 && Var_Get(0x5B) > 0)
                lv = Var_Get(0x5B);
            else if (r == 0x12 && Var_Get(0x5C) > 0)
                lv = Var_Get(0x5C);
            else if (r == 0x13 && Var_Get(0x5D) > 0)
                lv = Var_Get(0x5D);
            else if (r == 0x14 && Var_Get(0x5E) > 0)
                lv = Var_Get(0x5E);
            if (lv > 0) {
                g_Save.servantLevel = lv;
                Save_RecalcParams(g_Save.servantLevel);
                g_Save.nextExp = Level_GetNextExp(g_Save.servantLevel);
                Save_FillMasterMp();
                Save_FillServantHpMp();
                g_Save.totalExp = 0;
                for (int i = 1; i < lv; i++)
                    g_Save.totalExp += Level_GetNextExp(i);
            }
            t.flags[0] = 0x7B;
            t.flags[1] = 0x7F;
            t.items[0][0] = 0x190003;
            t.items[0][1] = 0x1A0003;
            t.items[1][0] = 0x190002;
            t.items[1][1] = 0x1A0002;
            for (int i = 0; i < 2; i++) {
                if (Flag_Get(t.flags[i])) {
                    int id = g_Save.playerProfile == 0 ? t.items[i][0] : t.items[i][1];
                    if (id != -1) {
                        Item *it = Item_Find(id >> 16, id & 0xFFFF);
                        if (it)
                            Inventory_SetCount(it->a, it->b, 1);
                    }
                }
            }
            SvtSelect_SetPhase(s->seq, 1);
        } else {
            SvtSelect_SetState(s->seq, SvtSelect_UpdateMain_method, 0);
        }
        break;
    case 1:
        H h(s);
        int e = Layout_IsMotionStop(&h.p->lay);
        S *q = h.p;
        if (e)
            SvtSelect_SetState(q->seq, SvtSelect_Unload_method, 0);
        break;
    }
}
}
