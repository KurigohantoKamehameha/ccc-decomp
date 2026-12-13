#include "game/layout.h"

typedef struct {
    char pad[0x50];
    Layout layout;
    char padB0[0x140];
    char sequence[0x10];
    int step;
    char pad204[0x10];
    int selection;
} Menu;

extern const char D_089B9F28[1];
extern const char D_089B9FB4[1];
extern const char D_089B9FC4[1];
extern const char D_089B9FD4[1];
extern const char D_089B9FE4[1];
extern const char D_089B9FF0[1];
extern void func_088B67B0(Layout *, int, int, int, int, int);
extern void func_088B6F70(Layout *, const char *, int);
extern int func_088B6C88(Layout *);
extern void Se_Play(int);
extern void func_089A36D4(void *, int);
extern void func_089A3694(void *, const char *, int);

void func_088A3B0C(Menu *menu)
{
    switch (menu->step) {
    case 0: {
        Layout *layout = &menu->layout;
        func_088B67B0(layout, 0x428, 0x428, 0x266, 1, 1);
        int initial = 0x134000C;
        func_088B6F70(layout, D_089B9FB4, initial);
        func_088B6F70(layout, D_089B9FC4, initial);
        func_088B6F70(layout, D_089B9FD4, initial);
        switch (menu->selection) {
        case 0:
            func_088B6F70(layout, D_089B9FE4, 0x2660001);
            func_088B6F70(layout, D_089B9FF0, 0x2660002);
            break;
        case 1:
            func_088B6F70(layout, D_089B9FE4, 0x2660002);
            func_088B6F70(layout, D_089B9FF0, 0x2660003);
            break;
        case 2:
            func_088B6F70(layout, D_089B9FE4, 0x2660003);
            func_088B6F70(layout, D_089B9FF0, 0x2660004);
            break;
        }
        Layout_PlayMotion(layout, 0, 1, 0);
        Se_Play(0x222);
        func_089A36D4(menu->sequence, 1);
        break;
    }
    case 1:
        if (func_088B6C88(&menu->layout) == 1) {
            func_089A3694(menu->sequence, D_089B9F28, 0);
        }
        break;
    }
}
