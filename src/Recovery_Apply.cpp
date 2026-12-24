#include "game/recovery.h"

extern "C" {
extern int Recovery_HealHp(Actor *, Actor *, int, unsigned char);
extern int Recovery_HealMp(Actor *, Actor *, int, int, unsigned char);
extern int Recovery_HealHpPercent(Actor *, Actor *, int, unsigned char);
extern int Recovery_HealMpPercent(Actor *, Actor *, int, unsigned char);

void Recovery_Apply(Actor *source, Actor *target, Recovery *amount, int mode, int value, int extra)
{
    unsigned char kind = 0;
    switch (mode) {
    case 0:
    case 2:
    case 4:
        if (mode == 0 || mode == 4)
            amount->first = Recovery_HealHp(source, target, value, kind);
        if (mode == 2 || mode == 4)
            amount->second = Recovery_HealMp(source, target, value, extra, kind);
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
        if (mode == 1 || mode == 5 || mode == 7 || mode == 8)
            amount->first = Recovery_HealHpPercent(source, target, value, kind);
        if (mode == 3 || mode == 5 || mode == 8)
            amount->second = Recovery_HealMpPercent(source, target, value, kind);
        break;
    }
}
}
