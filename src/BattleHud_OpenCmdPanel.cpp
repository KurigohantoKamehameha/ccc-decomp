#include "game/battle.h"
#include "game/layout.h"
#include "game/battle_hud.h"
extern "C" {
void Layout_PlayMotion(void *, int, int, int);
void Layout_Update(void *);
}

struct BattleSideView : BattleSide {
    int Count() const
    {
        int n = 0;
        for (int i = 0; i < 6; i++)
            if (!used[i])
                n++;
        return n;
    }
};

extern "C" {
void Battle_PlayTurnVoice(Battle *);
}

extern "C" void BattleHud_OpenCmdPanel(
    BattleHud *hud, int kind, unsigned char restart, unsigned char skip, unsigned char on)
{
    Battle *b = Battle_Get();
    if (b) {
        hud->helpVisible = 0;
        hud->cmdPanelShown = !on;
        if (kind == 0 || kind == 1 || kind == 4) {
            BattleSideView *sd = (BattleSideView *)b->side;
            hud->foeCmdCount = sd[1].Count();
            hud->revealIndex = -1;
            for (int i = 0; i < 6; i++)
                hud->revealFrames[i] = 0;
            hud->revealing = hud->foeCmdCount > 0;
            if (!hud->revealing && !hud->cmdPanelShown) {
                hud->cmdPanelShown = 1;
                Battle_PlayTurnVoice(b);
            }
        }
        if (kind == 4) {
            hud->helpVisible = 1;
            return;
        }
        hud->cmdPanelKind = kind;
        switch (kind) {
        case -1:
            hud->cmdPanelVisible = 0;
            break;
        case 0:
            Layout_PlayMotion(hud, 5, restart, skip);
            break;
        case 1:
            Layout_PlayMotion(hud, 8, restart, skip);
            break;
        case 2:
            Layout_PlayMotion(hud, 2, restart, skip);
            if (skip)
                Layout_Update(hud);
            break;
        case 3:
            Layout_PlayMotion(hud, 3, restart, skip);
            hud->cmdPanelOpen = 1;
            break;
        }
        hud->cmdPanelVisible = 1;
        hud->helpVisible = 1;
    }
}
