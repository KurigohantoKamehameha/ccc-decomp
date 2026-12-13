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
    int pad218;
    unsigned char active;
} Menu;

extern const char D_08A2CA88[1], D_089B9F30[1];
extern void *D_08A29A48;
extern void List_Init(void *, void *);
extern void List_PushBack(void *, void *);
extern void func_088B9400(Icon *);
extern void __vec_new(Icon *, int, unsigned int, void (*)(Icon *));
extern void func_089A3548(void *);
extern void func_08805588(void *);
extern void func_0890F160(void *, int);
extern void func_089A3694(void *, const char *, int);

Menu *func_088A37D4(Menu *menu, int selection)
{
    List_Init(menu, 0);
    menu->type = D_08A2CA88;
    Layout_Init(&menu->layout);
    __vec_new(menu->icons, 4, sizeof(Icon), func_088B9400);
    void *sequence = menu->sequence;
    func_089A3548(sequence);
    func_08805588(menu->buffer);

    menu->selection = selection;
    menu->active = 0;
    if (menu->selection < 0) {
        menu->selection = 0;
    } else if (menu->selection >= 3) {
        menu->selection = 2;
    }

    List_PushBack(D_08A29A48, menu);
    func_0890F160(menu, 7);
    func_089A3694(sequence, D_089B9F30, 0);
    return menu;
}
