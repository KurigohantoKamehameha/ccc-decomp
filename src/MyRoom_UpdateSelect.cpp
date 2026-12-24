#include "game/save.h"
#include "game/layout.h"
#include "game/actor_funcs.h"

struct PMF {
    short d;
    short i;
    void *f;
};

struct Info {
    int a, b, c, d, e, f;
    unsigned char g;

    Info(const Info &o) : a(o.a), b(o.b), c(o.c), d(o.d), e(o.e), f(o.f), g(o.g) {}
};

struct SM {
    char p[16];
    int v;
    Info m;
};

struct Item {
    char p[0x1C];
    int cmd;
};

struct C {
    char p[0x50];
    Layout a, b;
    SM sm;
    char p140[0x1B0 - 0x140];
    int mode, page, pendingResult, result;
    Item topItems[5];
    int topCount;
    Item playerCostumes[6];
    int playerCostumeCount;
    Item servantCostumes[6];
    int servantCostumeCount;
    Item items3[2];
    int items3Count;
    Item maleItems[6];
    int maleItemCount;
    Item femaleItems[6];
    int femaleItemCount;
    int params[11];
    unsigned char changed, glassPickerActive, legPickerActive;
};

extern "C" {
extern const PMF MyRoom_StartOpen_method;
extern const char D_089BCF48[1];
int MenuInput_IsCrossPressed(unsigned char);
int MenuInput_IsCirclePressed(int);
void MyRoom_StartClose(C *);
void MyRoom_BackToTop(C *);
void MyRoom_OpenPage1(C *);
void MyRoom_OpenPage1Alt(C *);
void MyRoom_OpenPage2(C *);
void MyRoom_OpenPage4(C *);
void MyRoom_OpenPage5(C *);
void MyRoom_ReturnToPage4(C *);
void MyRoom_ReturnToPage4Alt(C *);
void MyRoom_OpenCostumePage(C *);
int MyRoom_GetItemCount(C *);
int MyRoom_IsPlayerCostume(C *, int);
int MyRoom_IsServantCostume(C *, int);
int MyRoom_IsPlayerItem(C *, int);
int MyRoom_HasAccessory(C *);
int MyRoom_HasOtherCostume(C *);
void MyRoom_SetViewerActive(C *, int);
int Layout_PlayMotion(Layout *, int, bool, int);
int Layout_IsMotionStop(Layout *);
void Layout_SetPartNamed(Layout *, const char *, int);
void Layout_SetPartSlotNamed(Layout *, const char *, int, int);
int Layout_GetFrame(Layout *);
void MyRoom_SetPhase(SM *, int);
void MyRoom_SetParam(SM *, const Info *);
void MyRoom_SetState(SM *, PMF, bool);
int MenuInput_SelectUpDownWrap(int *, int, int);
int MenuInput_SelectLeftRightRepeat(int *, int, int, int);
void Se_Play(int);
void Gallery_Open(void);
int Gallery_IsDone(void);
int NpcPack_Request(int);
int Pak_IsIdle(void);
void Player_LoadModel(int);
}
#define PLAY(m, r) Layout_PlayMotion(&c->a, m, 1, r)
#define STATE(n) MyRoom_SetPhase(&c->sm, n)
#define MOVE()                                                                                                         \
    int n = MyRoom_GetItemCount(c);                                                                                    \
    Info t = c->sm.m;                                                                                                  \
    MenuInput_SelectUpDownWrap(&t.a, n, 0);                                                                            \
    MyRoom_SetParam(&c->sm, &t)
#define ENTER()                                                                                                        \
    c->mode = c->page;                                                                                                 \
    Info t = c->sm.m;                                                                                                  \
    t.a = t.b;                                                                                                         \
    MyRoom_SetParam(&c->sm, &t);                                                                                       \
    c->result = c->pendingResult
#define DRESS()                                                                                                        \
    Actor_ApplyGlassColor(g_Save.glassColor, act);                                                                     \
    Actor_ApplyLegColor(g_Save.legColor, act)
#define SET2(k)                                                                                                        \
    g_Save.costumePart0 = k;                                                                                           \
    g_Save.costumePart1 = k;                                                                                           \
    if (act) {                                                                                                         \
        Actor_SetCostumeTextures(act, g_Save.costumePart0, g_Save.costumePart1);                                       \
        DRESS();                                                                                                       \
    }                                                                                                                  \
    Se_Play(0x2EC)
#define SET3(k)                                                                                                        \
    g_Save.costumePart0 = k;                                                                                           \
    g_Save.costumePart1 = k;                                                                                           \
    g_Save.costumePart2 = k;                                                                                           \
    if (act) {                                                                                                         \
        Actor_SetCostumeTextures3(act, g_Save.costumePart0, g_Save.costumePart1, g_Save.costumePart2);                 \
        DRESS();                                                                                                       \
    }                                                                                                                  \
    Se_Play(0x2EC)
#define COLOR(k)                                                                                                       \
    if (MyRoom_HasOtherCostume(c)) {                                                                                   \
        c->page = k;                                                                                                   \
        PLAY(0x12, 0);                                                                                                 \
        STATE(0x18);                                                                                                   \
        c->pendingResult = 0x1F;                                                                                       \
        c->params[9] = t.a;                                                                                            \
        Se_Play(3);                                                                                                    \
    } else {                                                                                                           \
        Se_Play(7);                                                                                                    \
    }

extern "C" void MyRoom_UpdateSelect(C *c)
{
    c->result = -1;
    switch (c->sm.v) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            switch (c->mode) {
            case 0:
                MyRoom_StartClose(c);
                break;
            case 1:
                MyRoom_BackToTop(c);
                break;
            case 2:
                MyRoom_OpenPage1(c);
                break;
            case 3:
                MyRoom_OpenPage1Alt(c);
                break;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount(c);
            Info t = c->sm.m;
            switch (c->mode) {
            case 0: {
                int cmd = c->topItems[t.a].cmd;
                if (cmd == 0) {
                    PLAY(5, 0);
                    STATE(3);
                } else if (cmd == 1) {
                    c->params[0] = t.a;
                    c->page = 1;
                    PLAY(1, 0);
                    STATE(1);
                    t.b = c->params[1];
                    MyRoom_SetParam(&c->sm, &t);
                } else if (cmd == 2) {
                    PLAY(5, 0);
                    STATE(3);
                } else if (cmd == 4) {
                    MyRoom_StartClose(c);
                } else if (cmd == 3) {
                    PLAY(5, 0);
                    STATE(5);
                }
                c->pendingResult = cmd;
                Se_Play(3);
                break;
            }
            case 1:
                if (t.a == 0) {
                    c->params[1] = t.a;
                    c->page = 2;
                    c->pendingResult = 5;
                    PLAY(2, 0);
                    STATE(1);
                    t.b = c->params[2];
                    MyRoom_SetParam(&c->sm, &t);
                } else if (t.a == 1) {
                    c->params[1] = t.a;
                    c->page = 3;
                    c->pendingResult = 6;
                    PLAY(2, 0);
                    Layout_SetPartSlotNamed(&c->a, D_089BCF48, 0x2990000, 2);
                    STATE(1);
                    t.b = c->params[3];
                    MyRoom_SetParam(&c->sm, &t);
                } else if (t.a == 2) {
                    MyRoom_BackToTop(c);
                }
                Se_Play(3);
                break;
            case 2: {
                int cmd = c->playerCostumes[t.a].cmd;
                if (MyRoom_IsPlayerCostume(c, cmd)) {
                    Se_Play(7);
                    return;
                }
                switch (cmd) {
                case 0xC: {
                    Info u = c->sm.m;
                    c->params[2] = u.a;
                    u.b = c->params[4];
                    MyRoom_SetParam(&c->sm, &u);
                    c->page = 4;
                    PLAY(0xA, 0);
                    STATE(0xC);
                    break;
                }
                case 0xD:
                    MyRoom_OpenPage1(c);
                    break;
                default:
                    STATE(0xA);
                    break;
                }
                c->pendingResult = cmd;
                Se_Play(3);
                break;
            }
            case 3: {
                int cmd = c->servantCostumes[t.a].cmd;
                if (MyRoom_IsServantCostume(c, cmd)) {
                    Se_Play(7);
                    return;
                }
                if (cmd == 0x13) {
                    MyRoom_OpenPage1Alt(c);
                } else {
                    c->changed = 1;
                    PLAY(6, 0);
                    STATE(7);
                }
                c->pendingResult = cmd;
                Se_Play(3);
                break;
            }
            }
        } else {
            MOVE();
        }
        break;
    case 1:
        if ((c->a.motion == 1 || c->a.motion == 2 || c->a.motion == 3 || c->a.motion == 4) &&
            Layout_GetFrame(&c->a) == 5) {
            Info t = c->sm.m;
            t.a = t.b;
            MyRoom_SetParam(&c->sm, &t);
            c->mode = c->page;
            if (c->mode == 0)
                Layout_SetPartNamed(&c->a, D_089BCF48, 0x2990001);
            c->result = c->pendingResult;
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0);
        break;
    case 2:
        if (Layout_IsMotionStop(&c->a))
            MyRoom_SetState(&c->sm, MyRoom_StartOpen_method, 0);
        break;
    case 3:
        if (Layout_IsMotionStop(&c->a)) {
            c->changed = 1;
            STATE(4);
            c->result = c->pendingResult;
        }
        break;
    case 4:
        if (!c->changed) {
            PLAY(0, 0);
            STATE(1);
        }
        break;
    case 5:
        Gallery_Open();
        STATE(6);
        break;
    case 6:
        if (Gallery_IsDone()) {
            PLAY(0, 0);
            STATE(1);
        }
        break;
    case 7:
        if (Layout_IsMotionStop(&c->a)) {
            c->result = c->pendingResult;
            STATE(8);
        }
        break;
    case 8:
        if (!c->changed) {
            PLAY(6, 1);
            STATE(9);
        }
        break;
    case 9:
        if (Layout_IsMotionStop(&c->a)) {
            c->pendingResult = -1;
            STATE(0);
        }
        break;
    case 10: {
        const Info &t = c->sm.m;
        switch (c->playerCostumes[t.a].cmd) {
        case 8:
            if (NpcPack_Request(0))
                STATE(0xB);
            break;
        case 9:
            if (NpcPack_Request(1))
                STATE(0xB);
            break;
        case 10:
            if (NpcPack_Request(2))
                STATE(0xB);
            break;
        case 11:
            if (NpcPack_Request(3))
                STATE(0xB);
            break;
        }
        break;
    }
    case 11:
        if (Pak_IsIdle()) {
            const Info &t = c->sm.m;
            switch (c->playerCostumes[t.a].cmd) {
            case 8:
                Player_LoadModel(0);
                break;
            case 9:
                Player_LoadModel(1);
                break;
            case 10:
                Player_LoadModel(2);
                break;
            case 11:
                Player_LoadModel(3);
                break;
            }
            int id = g_Save.playerId;
            if (id != -1) {
                Actor *act = Actor_FindById(id);
                if (act) {
                    Actor_SetShapeEnabled(act, 0);
                    DRESS();
                }
            }
            STATE(0);
        }
        break;
    case 12:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->a)) {
            MyRoom_SetViewerActive(c, 1);
            STATE(0xD);
        }
        break;
    case 13:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_SetViewerActive(c, 0);
            MyRoom_OpenPage2(c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount(c);
            Info t = c->sm.m;
            int cmd = c->items3[t.a].cmd;
            if (cmd == 0x14) {
                c->page = 5;
                PLAY(0xC, 0);
                STATE(0xF);
                c->params[4] = t.a;
                t.b = c->params[5];
            } else if (cmd == 0x15) {
                c->page = 7;
                PLAY(0x10, 0);
                STATE(0x15);
                c->params[4] = t.a;
                t.b = c->params[7];
            } else if (cmd == 0x16) {
                c->page = 9;
                PLAY(0x10, 0);
                STATE(0x15);
                c->params[4] = t.a;
                t.b = c->params[9];
            }
            MyRoom_SetParam(&c->sm, &t);
            c->pendingResult = cmd;
            Se_Play(3);
        } else {
            MOVE();
        }
        break;
    case 14:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0);
        break;
    case 15:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0x10);
        break;
    case 16:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenPage4(c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            MyRoom_GetItemCount(c);
            Info t = c->sm.m;
            switch (t.a) {
            case 0: {
                c->page = 5;
                g_Save.accessoryFlags |= 1;
                Actor *act = Actor_FindById(g_Save.playerId);
                if (act)
                    Actor_SetAccessoryFlags(act, g_Save.accessoryFlags, g_Save.accessoryFlags2);
                c->pendingResult = 0x17;
                c->params[5] = t.a;
                Se_Play(0x18);
                break;
            }
            case 1: {
                c->page = 5;
                g_Save.accessoryFlags &= ~1;
                Actor *act = Actor_FindById(g_Save.playerId);
                if (act)
                    Actor_SetAccessoryFlags(act, g_Save.accessoryFlags, g_Save.accessoryFlags2);
                c->pendingResult = 0x18;
                c->params[5] = t.a;
                Se_Play(0x18);
                break;
            }
            case 2:
                if (MyRoom_HasAccessory(c)) {
                    c->page = 6;
                    PLAY(0xE, 0);
                    STATE(0x12);
                    c->pendingResult = 0x19;
                    c->params[5] = t.a;
                    Se_Play(3);
                } else {
                    Se_Play(7);
                }
                break;
            }
            MyRoom_SetParam(&c->sm, &t);
        } else {
            MOVE();
        }
        break;
    case 17:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0xD);
        break;
    case 18:
        if (Layout_GetFrame(&c->a) == 5) {
            c->mode = c->page;
            Info t = c->sm.m;
            MyRoom_SetParam(&c->sm, &t);
            c->result = c->pendingResult;
            c->glassPickerActive = 1;
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0x13);
        break;
    case 19:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenPage5(c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            const Info &t = c->sm.m;
            int no = t.c * 6 + t.d + 1;
            int ok = 0;
            Actor *act = Actor_FindById(g_Save.playerId);
            if (act && no != Actor_GetGlassColorId(act) && Actor_ApplyGlassColor(no, act)) {
                g_Save.glassColor = no;
                ok = 1;
            }
            if (ok)
                Se_Play(3);
        } else {
            int row = 1, col = 5;
            Info t = c->sm.m;
            MenuInput_SelectLeftRightRepeat(&t.c, row, 0, 1);
            MenuInput_SelectUpDownWrap(&t.d, col, 0);
            MyRoom_SetParam(&c->sm, &t);
        }
        break;
    case 20:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
            c->glassPickerActive = 0;
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0x10);
        break;
    case 21:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0x16);
        break;
    case 22:
        if (MenuInput_IsCrossPressed(1)) {
            switch (g_Save.playerId) {
            case 0:
                MyRoom_ReturnToPage4(c);
                break;
            case 1:
                MyRoom_ReturnToPage4Alt(c);
                break;
            }
        } else if (MenuInput_IsCirclePressed(-1)) {
            Info t = c->sm.m;
            switch (g_Save.playerId) {
            case 0:
                if (MyRoom_IsPlayerItem(c, c->maleItems[t.a].cmd)) {
                    Se_Play(7);
                    return;
                }
                break;
            case 1:
                if (MyRoom_IsPlayerItem(c, c->femaleItems[t.a].cmd)) {
                    Se_Play(7);
                    return;
                }
                break;
            }
            MyRoom_GetItemCount(c);
            Actor *act = Actor_FindById(g_Save.playerId);
            switch (g_Save.playerId) {
            case 0:
                switch (c->maleItems[t.a].cmd) {
                case 0x1A:
                    SET2(0);
                    break;
                case 0x1B:
                    SET2(1);
                    break;
                case 0x1C:
                    SET2(2);
                    break;
                case 0x1D:
                    SET2(3);
                    break;
                case 0x1E:
                    SET2(4);
                    break;
                case 0x1F:
                    COLOR(8) break;
                }
                break;
            case 1:
                switch (c->femaleItems[t.a].cmd) {
                case 0x20:
                    SET3(0);
                    break;
                case 0x21:
                    SET3(1);
                    break;
                case 0x22:
                    SET3(2);
                    break;
                case 0x23:
                    SET3(3);
                    break;
                case 0x24:
                    SET3(4);
                    break;
                case 0x25:
                    COLOR(0xA) break;
                }
                break;
            }
        } else {
            MOVE();
        }
        break;
    case 23:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0xD);
        break;
    case 24:
        if (Layout_GetFrame(&c->a) == 5) {
            c->mode = c->page;
            Info t = c->sm.m;
            MyRoom_SetParam(&c->sm, &t);
            c->result = c->pendingResult;
            c->legPickerActive = 1;
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0x19);
        break;
    case 25:
        if (MenuInput_IsCrossPressed(1)) {
            MyRoom_OpenCostumePage(c);
        } else if (MenuInput_IsCirclePressed(-1)) {
            const Info &t = c->sm.m;
            int no = t.e * 6 + t.f + 1;
            int ok = 0;
            Actor *act = Actor_FindById(g_Save.playerId);
            if (act && no != Actor_GetLegColorId(act) && Actor_ApplyLegColor(no, act)) {
                g_Save.legColor = no;
                ok = 1;
            }
            if (ok)
                Se_Play(3);
        } else {
            int row = 1, col = 5;
            Info t = c->sm.m;
            MenuInput_SelectLeftRightRepeat(&t.e, row, 0, 1);
            MenuInput_SelectUpDownWrap(&t.f, col, 0);
            MyRoom_SetParam(&c->sm, &t);
        }
        break;
    case 26:
        if (Layout_GetFrame(&c->a) == 5) {
            ENTER();
            c->legPickerActive = 0;
        }
        if (Layout_IsMotionStop(&c->a))
            STATE(0x16);
        break;
    }
}
