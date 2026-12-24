#include "game/save.h"
#include "game/layout.h"
extern "C" {
struct Info { int a; unsigned char b; };
struct S { char p[0x50]; Layout lay; char seq[0x10]; int state; Info info; char text[0x14]; char dialog[0x100]; int dialogState, dialogChoice, dialogYesSound; };
extern const char SvtSelect_UpdateClose_method[1];
void Layout_PlayMotion(Layout *, int, int, int); void SvtSelect_SetPhase(void *, int); void SvtSelect_SetState(void *, const char *, int); void SvtSelect_SetParam(void *, Info *);
int MenuInput_IsCirclePressed(int); int MenuInput_SelectUpDownWrap(int *, int, int); void Var_Set(int, int); void PopupDialog_SetMode(void *, int); void PopupDialog_SetNoPause(void *, int); void PopupDialog_SetLayer(void *, int); void PopupDialog_SetText(void *, void *, int); void *Chunk_Find(void *, int);
inline void Serv(int v) { g_Save.servantId = v; g_Save.chosenServantId = v; }
void SvtSelect_UpdateMain(S *s)
{
    switch (s->state) {
    case 0:
        int prev = s->info.a;
        Info info;
        info.a = prev;
        info.b = s->info.b;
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
            PopupDialog_SetNoPause(s->dialog, 0);
            PopupDialog_SetLayer(s->dialog, 1);
            PopupDialog_SetMode(s->dialog, 4);
            s->dialogYesSound = 0x2D9;
            int id = 10;
            if (g_Save.servantId == 0x12 && g_Save.playerId == 0) {
                PopupDialog_SetMode(s->dialog, 6);
                id = 11;
            }
            PopupDialog_SetText(s->dialog, Chunk_Find(s->text, id), 0);
            SvtSelect_SetPhase(s->seq, 1);
        } else {
            int r = MenuInput_SelectUpDownWrap(&cur, 3, 0);
            if (r == 2) {
                info.a = cur;
                SvtSelect_SetParam(s->seq, &info);
                if (prev == 0 && cur == 1)
                    Layout_PlayMotion(&s->lay, 1, 1, 0);
                else if (prev == 1 && cur == 2)
                    Layout_PlayMotion(&s->lay, 2, 1, 0);
                else if (prev == 2 && cur == 3)
                    Layout_PlayMotion(&s->lay, 3, 1, 0);
                else if (prev == 3 && cur == 0)
                    Layout_PlayMotion(&s->lay, 4, 1, 0);
            } else if (r == 1) {
                info.a = cur;
                SvtSelect_SetParam(s->seq, &info);
                if (prev == 0 && cur == 3)
                    Layout_PlayMotion(&s->lay, 5, 1, 0);
                else if (prev == 3 && cur == 2)
                    Layout_PlayMotion(&s->lay, 6, 1, 0);
                else if (prev == 2 && cur == 1)
                    Layout_PlayMotion(&s->lay, 7, 1, 0);
                else if (prev == 1 && cur == 0)
                    Layout_PlayMotion(&s->lay, 8, 1, 0);
            }
        }
        break;
    case 1:
        int r = s->dialogState;
        if (r == 3) {
            if (s->dialogChoice == 0)
                SvtSelect_SetState(s->seq, SvtSelect_UpdateClose_method, 0);
            else
                SvtSelect_SetPhase(s->seq, 0);
        } else if (r == 0) {
            SvtSelect_SetPhase(s->seq, 0);
        }
        break;
    }
}
}
