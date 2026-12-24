#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" { void Layout_PlayMotion(void *, int, int, int); void Layout_Update(void *); }

struct BattleSideView : BattleSide {
    int Count() const { int n = 0; for (int i = 0; i < 6; i++) if (!used[i]) n++; return n; }
};



extern "C" { void Battle_PlayTurnVoice(Battle *); }
extern "C" void BattleHud_OpenCmdPanel(BattleHud *s, int kind, unsigned char a, unsigned char skip, unsigned char on)
{
    Battle *b = Battle_Get();
    if (b) {
        s->helpVisible = 0;
        s->f7F0 = !on;
        if (kind == 0 || kind == 1 || kind == 4) {
            BattleSideView *sd = (BattleSideView *)b->side;
            s->foeCmdCount = sd[1].Count();
            s->f81C = -1;
            for (int i = 0; i < 6; i++)
                s->f820[i] = 0;
            s->revealing = s->foeCmdCount > 0;
            if (!s->revealing && !s->f7F0) {
                s->f7F0 = 1;
                Battle_PlayTurnVoice(b);
            }
        }
        if (kind == 4) {
            s->helpVisible = 1;
            return;
        }
        s->cmdPanelKind = kind;
        switch (kind) {
        case -1:
            s->cmdPanelVisible = 0;
            break;
        case 0:
            Layout_PlayMotion(s, 5, a, skip);
            break;
        case 1:
            Layout_PlayMotion(s, 8, a, skip);
            break;
        case 2:
            Layout_PlayMotion(s, 2, a, skip);
            if (skip)
                Layout_Update(s);
            break;
        case 3:
            Layout_PlayMotion(s, 3, a, skip);
            s->f908 = 1;
            break;
        }
        s->cmdPanelVisible = 1;
        s->helpVisible = 1;
    }
}
