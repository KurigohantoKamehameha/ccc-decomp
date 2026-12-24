#include "game/save.h"
#include "game/layout.h"
#include "game/svt_select.h"
extern "C" {
struct Info {
    int a;
    unsigned char b;
};

extern const char SvtSelect_UpdateClose_method[1];
void Layout_PlayMotion(Layout *, int, int, int);
void SvtSelect_SetPhase(void *, int);
void SvtSelect_SetState(void *, const char *, int);
void SvtSelect_SetParam(void *, Info *);
int MenuInput_IsCirclePressed(int);
int MenuInput_SelectUpDownWrap(int *, int, int);
void Var_Set(int, int);
void PopupDialog_SetMode(void *, int);
void PopupDialog_SetNoPause(void *, int);
void PopupDialog_SetLayer(void *, int);
void PopupDialog_SetText(void *, void *, int);
void *Chunk_Find(void *, int);

inline void Serv(int v)
{
    g_Save.servantId = v;
    g_Save.chosenServantId = v;
}

void SvtSelect_UpdateMain(SvtSelect *svtSelect)
{
    switch (svtSelect->state.phase) {
    case 0:
        int prev = svtSelect->params.cursor;
        Info info;
        info.a = prev;
        info.b = svtSelect->params.finished.v;
        int cur = prev;
        if (MenuInput_IsCirclePressed(3)) {
            switch (cur) {
            case 0:
                Serv(0x11);
                break;
            case 1:
                Serv(0x12);
                break;
            case 2:
                Serv(0x13);
                break;
            case 3:
                Serv(0x14);
                break;
            }
            Var_Set(0x15, g_Save.servantId);
            PopupDialog_SetNoPause(&svtSelect->dialog, 0);
            PopupDialog_SetLayer(&svtSelect->dialog, 1);
            PopupDialog_SetMode(&svtSelect->dialog, 4);
            svtSelect->dialog.yesSound = 0x2D9;
            int id = 10;
            if (g_Save.servantId == 0x12 && g_Save.playerId == 0) {
                PopupDialog_SetMode(&svtSelect->dialog, 6);
                id = 11;
            }
            PopupDialog_SetText(&svtSelect->dialog, Chunk_Find(&svtSelect->text, id), 0);
            SvtSelect_SetPhase(&svtSelect->state, 1);
        } else {
            int r = MenuInput_SelectUpDownWrap(&cur, 3, 0);
            if (r == 2) {
                info.a = cur;
                SvtSelect_SetParam(&svtSelect->state, &info);
                if (prev == 0 && cur == 1)
                    Layout_PlayMotion(&svtSelect->layout, 1, 1, 0);
                else if (prev == 1 && cur == 2)
                    Layout_PlayMotion(&svtSelect->layout, 2, 1, 0);
                else if (prev == 2 && cur == 3)
                    Layout_PlayMotion(&svtSelect->layout, 3, 1, 0);
                else if (prev == 3 && cur == 0)
                    Layout_PlayMotion(&svtSelect->layout, 4, 1, 0);
            } else if (r == 1) {
                info.a = cur;
                SvtSelect_SetParam(&svtSelect->state, &info);
                if (prev == 0 && cur == 3)
                    Layout_PlayMotion(&svtSelect->layout, 5, 1, 0);
                else if (prev == 3 && cur == 2)
                    Layout_PlayMotion(&svtSelect->layout, 6, 1, 0);
                else if (prev == 2 && cur == 1)
                    Layout_PlayMotion(&svtSelect->layout, 7, 1, 0);
                else if (prev == 1 && cur == 0)
                    Layout_PlayMotion(&svtSelect->layout, 8, 1, 0);
            }
        }
        break;
    case 1:
        int r = svtSelect->dialog.state;
        if (r == 3) {
            if (svtSelect->dialog.choice == 0)
                SvtSelect_SetState(&svtSelect->state, SvtSelect_UpdateClose_method, 0);
            else
                SvtSelect_SetPhase(&svtSelect->state, 0);
        } else if (r == 0) {
            SvtSelect_SetPhase(&svtSelect->state, 0);
        }
        break;
    }
}
}
