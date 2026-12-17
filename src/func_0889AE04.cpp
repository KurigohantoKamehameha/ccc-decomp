extern "C" {
#include "game/layout.h"

struct Screen {
    char pad00[0x44];
    void *vtable;
    char pad48[8];
    Layout layout;
    char panel[0x60];
    char member110[0x30];
    char member140[0xC];
    char sequence[0x24];
    char display[0x130];
    int kind;
    int state;
    int f2A8;
    int f2AC;
    int f2B0;
    int f2B4;
    unsigned char f2B8;
    unsigned char f2B9;
    char member2BA[2];
};

extern char D_08A2C9E8[1];
extern void *D_08A29A48;
extern char D_089B8EB0[1];
extern char D_089B8EB8[1];
void List_Init(void *, int);
void func_0888CD5C(void *);
void func_088BA844(void *, unsigned int, int, int, int);
void func_08805588(void *);
void func_089A2C74(void *);
void func_08873C34(void *);
void func_088B97FC(void *);
void List_PushBack(void *, void *);
void func_0890F160(void *, int);
void func_08874024(void *, int);
void func_0887402C(void *, int);
void func_088740C8(void *, int);
void func_089A2DD0(void *, void *, int);
void func_089686DC(int);
void func_088056D4(int);
int func_0889B788(Screen *);
void func_088B9834(void *);

Screen *func_0889AE04(Screen *screen, int kind, int first, int second)
{
    List_Init(screen, 0);
    screen->vtable = D_08A2C9E8;
    Layout_Init(&screen->layout);
    func_0888CD5C(screen->panel);
    func_088BA844(screen->member110, 0xC0000000, 6, 0, 0);
    func_08805588(screen->member140);
    func_089A2C74(screen->sequence);
    func_08873C34(screen->display);
    screen->kind = kind;
    screen->state = 1;
    screen->f2A8 = 0;
    screen->f2AC = 0;
    screen->f2B0 = first;
    screen->f2B4 = second;
    screen->f2B8 = 0;
    screen->f2B9 = 1;
    func_088B97FC(screen->member2BA);
    List_PushBack(D_08A29A48, screen);
    func_0890F160(screen, 7);
    func_08874024(screen->display, 1);
    func_0887402C(screen->display, 4);
    func_088740C8(screen->display, 0);
    if (screen->kind == 6) {
        screen->state = 2;
        func_089A2DD0(screen->sequence, D_089B8EB0, 0);
    } else {
        func_089A2DD0(screen->sequence, D_089B8EB8, 0);
    }
    if (screen->kind == 4) {
        func_089686DC(2);
        func_088056D4(1);
    }
    if (func_0889B788(screen)) screen->state = 0;
    func_088B9834(screen->member2BA);
    return screen;
}
}
