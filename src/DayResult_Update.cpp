#include "game/mob.h"
#include "game/day_result.h"
#include "game/item_funcs.h"
#include "game/mob_funcs.h"
#include "game/day_result_funcs.h"
#include "game/day_result_globals.h"

union Color {
    int v;
    unsigned char b[4];
};

extern "C" {
extern const char *D_08A294B4[2];
extern const char D_089BC64C[], D_089BC65C[], D_089BC66C[], D_089BC67C[];
Color Mob_GetPartColor(void *, int);
void Mob_SetPartColor(void *, int, int);
}

extern "C" int Mob_FindPart(MobLayout *m, const char *name);
extern "C" void Mob_Update(Mob *o);

void DayResult_Update(DayResult *dayResult)
{
    if (dayResult->step) {
        dayResult->step--;
        return;
    }
    if (dayResult->nextState != -1) {
        dayResult->activeState = dayResult->nextState;
        dayResult->nextState = -1;
    }
    switch (dayResult->activeState) {
    case 1:
        DayResult_UpdateAnimation(dayResult);
        break;
    case 2:
        DayResult_UpdateClose(dayResult);
        break;
    }
    Mob_Update(((Mob *)dayResult->mob));
    Mob_UpdateParts((MobLayout *)(((Mob *)dayResult->mob)->layout), 0, 0, 0);
    for (int i = 0; i < 2; i++) {
        int p = Mob_FindPart((MobLayout *)(((Mob *)dayResult->mob)->layout), D_08A294B4[i]);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)dayResult->mob)->layout, p);
            if (Item_HasRoundItem(i)) {
                c.b[0] = 0xFF;
                c.b[1] = 0xFF;
                c.b[2] = 0x8C;
            } else {
                c.b[0] = 0x96;
                c.b[1] = 0x96;
                c.b[2] = 0x96;
            }
            Mob_SetPartColor(((Mob *)dayResult->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x34);
        int p = Mob_FindPart((MobLayout *)(((Mob *)dayResult->mob)->layout), D_089BC64C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)dayResult->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)dayResult->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x35);
        int p = Mob_FindPart((MobLayout *)(((Mob *)dayResult->mob)->layout), D_089BC65C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)dayResult->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)dayResult->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x32);
        int p = Mob_FindPart((MobLayout *)(((Mob *)dayResult->mob)->layout), D_089BC66C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)dayResult->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)dayResult->mob)->layout, p, c.v);
        }
    }
    {
        int col = DayResult_GetStatColor(dayResult, 0x33);
        int p = Mob_FindPart((MobLayout *)(((Mob *)dayResult->mob)->layout), D_089BC67C);
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)dayResult->mob)->layout, p);
            c.b[0] = col & 0xFF;
            c.b[1] = (col >> 8) & 0xFF;
            c.b[2] = (col >> 16) & 0xFF;
            Mob_SetPartColor(((Mob *)dayResult->mob)->layout, p, c.v);
        }
    }
    if (DayResult_GetCharaFaces(dayResult, 0, 0)) {
        int p = Mob_FindPart((MobLayout *)(((Mob *)dayResult->mob)->layout), (*(const char * *)D_08A294BC));
        if (p != -1) {
            Color c;
            c = Mob_GetPartColor(((Mob *)dayResult->mob)->layout, p);
            c.b[0] = 0xFF;
            c.b[1] = 0xFF;
            c.b[2] = 0x8C;
            Mob_SetPartColor(((Mob *)dayResult->mob)->layout, p, c.v);
        }
    }
}