#include "game/layout.h"

typedef struct Icon {
    char fields[0x50];
} Icon;

typedef struct {
    char pad[0x44];
    const void *type;
    char pad48[8];
    Layout layout;
    Icon icons[4];
    char sequence[0x18];
    char buffer[0xC];
    int selection;
    int duration, frame, arg, kind;
} Menu;

extern const char D_08A2C738[1], D_089B7140[1];
extern void *D_08A29A48;
extern void List_Init(void *, void *);
extern void List_PushBack(void *, void *);
extern void func_088B9400(Icon *);
extern void __vec_new(Icon *, int, unsigned int, void (*)(Icon *));
extern void func_089A112C(void *);
extern void func_08805588(void *);
extern void func_0890F160(void *, int);
extern void func_089A1278(void *, const char *, int);

extern int func_0888619C(int);
extern int func_088866F4(int, int *, int *);
extern void Flag_Set(int, int);

Menu *InfoMatPop_Ctor(Menu *menu, int kind, int selection, int arg)
{
    List_Init(menu, 0);
    menu->type = D_08A2C738;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Icon), func_088B9400);
    void *sequence = menu->sequence;
    func_089A112C(sequence);
    func_08805588(menu->buffer);

    menu->selection = selection;
    menu->duration = 90;
    menu->frame = 0;
    menu->arg = arg;
    menu->kind = kind;

    int flags[6] = {-1};
    int values[6] = {-1};
    if (func_088866F4(func_0888619C(kind), flags, values)) {
        int i;
        for (i = 0; i <= selection && i < 5; ++i) {
            if (flags[i] != -1)
                Flag_Set(flags[i], 1);
        }
    }

    List_PushBack(D_08A29A48, menu);
    func_0890F160(menu, 7);
    func_089A1278(sequence, D_089B7140, 0);
    return menu;
}
