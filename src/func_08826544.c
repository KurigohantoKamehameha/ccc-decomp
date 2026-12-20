#include "game/recovery.h"

extern int Chara_GetMaxHp(Actor *);
extern int Chara_GetHp(Actor *);
extern void func_08826DDC(Actor *, int);
extern void func_088272C4(Actor *, int);

static inline int Percentage(int maximum, int percent)
{
    int product = (int)((unsigned int)maximum * percent);
    return (int)((float)product / 100.0f);
}

void func_08826544(Actor *actor, Recovery *amount, int mode, int value)
{
    switch (mode) {
    case 0: case 2: case 4:
        if (mode == 0 || mode == 4) amount->first = value;
        if (mode == 2 || mode == 4) amount->second = value;
        break;
    case 1: case 3: case 5: case 7: case 8:
        if (mode == 1 || mode == 5 || mode == 7 || mode == 8)
            amount->first = Percentage(Chara_GetMaxHp(actor), value);
        if (mode == 3 || mode == 5 || mode == 8)
            amount->second = Percentage(Chara_GetHp(actor), value);
        break;
    }
    int first = amount->first;
    if (first > 0) func_08826DDC(actor, first);
    int second = amount->second;
    if (second > 0) func_088272C4(actor, second);
}
