#include "game/recovery.h"

extern int func_088261BC(Actor *, Actor *, int, unsigned char);
extern int func_088262D8(Actor *, Actor *, int, int, unsigned char);
extern int func_0882626C(Actor *, Actor *, int, unsigned char);
extern int func_08826368(Actor *, Actor *, int, unsigned char);

void func_088263D4(Actor *source, Actor *target, Recovery *amount, int mode, int value, int extra)
{
    unsigned char kind = 0;
    switch (mode) {
    case 0: case 2: case 4:
        if (mode == 0 || mode == 4)
            amount->first = func_088261BC(source, target, value, kind);
        if (mode == 2 || mode == 4)
            amount->second = func_088262D8(source, target, value, extra, kind);
        break;
    case 1: case 3: case 5: case 7: case 8:
        if (mode == 1 || mode == 5 || mode == 7 || mode == 8)
            amount->first = func_0882626C(source, target, value, kind);
        if (mode == 3 || mode == 5 || mode == 8)
            amount->second = func_08826368(source, target, value, kind);
        break;
    }
}
