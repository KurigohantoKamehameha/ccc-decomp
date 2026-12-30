#include "game/unsized.h"
struct Entry { int id; char pad04[0x38]; int done; };
extern const char D_08A235E8[UNSIZED];
extern struct Entry *func_0897A4AC(int);
extern int func_08979C94(int);
extern void func_089848EC(int, const char *);
extern void func_0897A018(void);

void func_08979A9C(void)
{
    int i;
    struct Entry *entry;
    for (i = 0; i < 10; i++) {
        entry = func_0897A4AC(i);
        if (entry != 0 && entry->done != 1) {
            if (func_08979C94(entry->id) != 0)
                func_089848EC(1, D_08A235E8);
            entry->done = 1;
        }
    }
    func_0897A018();
}
