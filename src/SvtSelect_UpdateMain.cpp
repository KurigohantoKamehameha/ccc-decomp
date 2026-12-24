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

void SvtSelect_UpdateMain(SvtSelect *s)
{
    switch (s->state.phase) {
    case 0:
        int prev = s->params.cursor;
        Info info;
        info.a = prev;
        info.b = s->params.finished.v;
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
            PopupDialog_SetNoPause(&s->dialog, 0);
            PopupDialog_SetLayer(&s->dialog, 1);
            PopupDialog_SetMode(&s->dialog, 4);
            s->dialog.yesSound = 0x2D9;
            int id = 10;
            if (g_Save.servantId == 0x12 && g_Save.playerId == 0) {
                PopupDialog_SetMode(&s->dialog, 6);
                id = 11;
            }
            PopupDialog_SetText(&s->dialog, Chunk_Find(&s->text, id), 0);
            SvtSelect_SetPhase(&s->state, 1);
        } else {
            int r = MenuInput_SelectUpDownWrap(&cur, 3, 0);
            if (r == 2) {
                info.a = cur;
                SvtSelect_SetParam(&s->state, &info);
                if (prev == 0 && cur == 1)
                    Layout_PlayMotion(&s->layout, 1, 1, 0);
                else if (prev == 1 && cur == 2)
                    Layout_PlayMotion(&s->layout, 2, 1, 0);
                else if (prev == 2 && cur == 3)
                    Layout_PlayMotion(&s->layout, 3, 1, 0);
                else if (prev == 3 && cur == 0)
                    Layout_PlayMotion(&s->layout, 4, 1, 0);
            } else if (r == 1) {
                info.a = cur;
                SvtSelect_SetParam(&s->state, &info);
                if (prev == 0 && cur == 3)
                    Layout_PlayMotion(&s->layout, 5, 1, 0);
                else if (prev == 3 && cur == 2)
                    Layout_PlayMotion(&s->layout, 6, 1, 0);
                else if (prev == 2 && cur == 1)
                    Layout_PlayMotion(&s->layout, 7, 1, 0);
                else if (prev == 1 && cur == 0)
                    Layout_PlayMotion(&s->layout, 8, 1, 0);
            }
        }
        break;
    case 1:
        int r = s->dialog.state;
        if (r == 3) {
            if (s->dialog.choice == 0)
                SvtSelect_SetState(&s->state, SvtSelect_UpdateClose_method, 0);
            else
                SvtSelect_SetPhase(&s->state, 0);
        } else if (r == 0) {
            SvtSelect_SetPhase(&s->state, 0);
        }
        break;
    }
}
}
