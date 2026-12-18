typedef struct {
    char pad00[0xFC];
    int mode;
    int field100;
    int selection;
} Menu;

extern int D_08A287A0, D_08A287A4;
extern void func_0880562C(void *, int, int);

void func_0887402C(Menu *menu, int mode)
{
    if (menu->mode == mode) return;
    menu->mode = mode;
    switch (menu->mode) {
    case 0:
        menu->selection = -1;
        break;
    case 1:
        menu->selection = -1;
        break;
    case 2:
        menu->selection = -1;
        break;
    case 3:
    case 4:
    case 5:
    case 6:
        menu->selection = menu->mode != 3;
        func_0880562C(menu, D_08A287A0, D_08A287A4);
        break;
    }
}
