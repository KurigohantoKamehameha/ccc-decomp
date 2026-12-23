#include "game/battle_digits.h"

extern "C" {
#include "game/actor.h"
#include "game/funcs.h"

int Skill_GetIcon(int);
int Skill_GetMpCost(int, Actor *, unsigned char);
void BattleHud_DrawFourDigits(int, int, int, unsigned, int);
int Text_Draw(float, float, int, int, const char *, int, unsigned, float, float, int, unsigned, int, int, int, int);
extern unsigned char D_08A2868C;
extern int D_08A28690;
extern char D_08A2D734[1];
extern char D_089B16C0[1];
int sprintf(char *, const char *, ...);

void BattleHud_DrawSkillRow(int iconX, int iconY, int nameX, int nameY, int costX, int costY,
                   int skill, unsigned color, int row, Actor *actor, unsigned char selected,
                   unsigned iconColor)
{
    int icon = Skill_GetIcon(skill);
    int offset = row * 21;
    BattleHud_DrawSprite(iconX, iconY + offset, 1.0f, 1.0f, 0.0f, iconColor, 0, 0, icon, 0, 15, 1, 1);
    Text_Draw(nameX, nameY + offset + 8, 15, 15, (const char *)ChaData_Text0(skill),
              16, color, 1.0f, 1.0f, 0, 0x200000, 0, 15, 0, 0);
    int cost = Skill_GetMpCost(skill, actor, 0);
    BattleHud_DrawFourDigits(cost, costX, costY + offset, color, 15);
    if (selected) {
        D_08A2868C = 1;
        char *buffer = D_08A2D734;
        D_08A28690 = 2;
        sprintf(buffer, D_089B16C0, ChaData_Text4(skill));
    }
}
}
