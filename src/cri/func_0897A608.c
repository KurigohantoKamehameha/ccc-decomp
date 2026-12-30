#include "game/unsized.h"
struct Config { int f00, f04, f08; };
extern const char D_08A23818[UNSIZED], D_08A23824[UNSIZED];
extern int func_08984BB0(int, int);
extern void func_08984A78(int, const char *, int);

int func_0897A608(struct Config *config, int *size)
{
    struct Config copy;
    int unit, first, second;
    copy.f00 = config->f00;
    copy.f04 = config->f04;
    copy.f08 = config->f08;
    config = &copy;
    if (size == 0) {
        func_08984A78(0, D_08A23824, -2);
        return -2;
    }
    *size = -1;
    if (config->f00 < 0 || config->f04 < 0 || config->f08 < 0) {
        func_08984A78(0, D_08A23818, -2);
        return -2;
    }
    unit = (config->f08 + 7) / 8 * 8 + 0x140;
    first = config->f00 != 0 ? func_08984BB0(unit, config->f00) : 0;
    second = config->f04 != 0 ? func_08984BB0(unit, config->f04) : 0;
    *size = first + second;
    return 0;
}
