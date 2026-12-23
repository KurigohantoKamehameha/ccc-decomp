#include "game/funcs.h"
#include "game/vec.h"

struct Item {
    Vec2W pos;
    char pad10[0x18];
    int f28;
    char pad2C[0xC];
    int f38;
    char pad3C[0x14];
    Item();
};
struct Obj {
    char pad0[0x44];
    void *vptr;
    char pad48[8];
    int f50;
    char pad54[0xC];
    Item items[3];
    int f150[3];
    int f15C;
    int f160;
    char f164[0xC];
    char f170[0x1020];
    char f1190[0x80];
    char f1210[0x80];
    char pad1290[0x80];
    char f1310[0x80];
    int f1390;
    int f1394;
    int f1398;
    int f139C;
    int f13A0;
    int f13A4;
    int f13A8;
    int f13AC;
    int f13B0;
    int f13B4;
    int f13B8;
    char f13BC[0x102];
    char pad14BE[2];
    char f14C0[0x130];
    char f15F0[0x1020];
    char f2610[0x80];
    int f2690;
    int f2694;
    int f2698;
    int f269C;
    int f26A0;
    int f26A4;
    int f26A8;
    int f26AC;
    char f26B0[0x81];
    char pad2731[3];
    int f2734;
    bool f2738;
};
extern "C" {
extern char DungeonHud_vtable[1];
void __vec_new(void *, int, int, void (*)(void *));
void Surface_Ctor(void *);
void FileBuf_Ctor(void *);
void PopupDialog_CtorEx(void *, int, int);
void *memset(void *, int, int);
void Surface_SetResource(void *, int);
}
extern "C" Obj *DungeonHud_Ctor(Obj *o) {
    unsigned int i;
    List_Init(o, 0);
    o->vptr = DungeonHud_vtable;
    __vec_new(o->items, 3, 0x50, Surface_Ctor);
    FileBuf_Ctor(o->f164);
    PopupDialog_CtorEx(o->f14C0, 0, 1);
    memset(o->f150, 0, 0xC);
    o->f50 = 0;
    memset(o->f170, -1, 0x1020);
    memset(o->f1190, -1, 0x80);
    memset(o->f1210, 0, 0x80);
    memset(o->f13BC, 0, 0x102);
    memset(o->f1310, -1, 0x80);
    o->f15C = 0;
    o->f1390 = 0;
    o->f1394 = 0;
    o->f13A4 = 0;
    o->f1398 = 0;
    o->f13A8 = 0;
    o->f13AC = 0;
    o->f13B0 = 0;
    o->f13B4 = 0;
    o->f139C = -1;
    o->f13A0 = -1;
    o->f2734 = -1;
    memset(o->f15F0, 0, 0x1020);
    memset(o->f2610, -1, 0x80);
    memset(o->f26B0, 0, 0x81);
    o->f2690 = -1;
    o->f2694 = 0;
    o->f2698 = 0;
    o->f26A4 = 0;
    o->f269C = 0;
    o->f26A8 = 0;
    o->f26AC = 0;
    o->f2738 = true;
    for (i = 0; i < 3; i++) {
        Item *it = &o->items[i];
        Vec2W p;
        p.x = 0.0f;
        p.y = 0.0f;
        it->pos = p;
        it->f28 = 6;
        Surface_SetResource(it, 0x100014);
        it->f38 = 1;
    }
    return o;
}
