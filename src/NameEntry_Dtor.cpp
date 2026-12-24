#include "game/layout.h"

struct Scr {
    char p[0x44];
    void *vtable;
};

extern "C" {
extern char NameEntry_vtable[1];
void ScrollBar_Release(void *);
void CharTable_Clear(void *);
void Layout_Release(Layout *);
void NameEntry_Unload(void *);
void NameEntryState_Dtor(void *, int);
void CharTable_Dtor(void *, int);
void FileBuf_Dtor(void *, int);
void ScrollBar_Dtor(void *, int);
void PopupDialog_Dtor(void *, int);
void Layout_Delete(Layout *, int);
void NameEntryRes_Dtor(void *, int);
void Task_Dtor(void *, int);
void Mem_Free(void *);
}

struct H {
    int flags;
    char *self;

    H(char *s, int f)
    {
        self = s;
        flags = f;
    }
};

extern "C" void NameEntry_Dtor(char *self, int flags)
{
    int g = flags;
    char *q = self;
    if (q) {
        char *v = q;
        H h(q, g);
        q = NameEntry_vtable;
        ((Scr *)v)->vtable = q;
        char *a = (char *)v + 0x1F0;
        ScrollBar_Release(a);
        q = h.self;
        char *c = q + 0x28C;
        CharTable_Clear(c);
        q = h.self;
        Layout *l = (Layout *)(q + 0x60);
        Layout_Release(l);
        q = h.self;
        NameEntry_Unload(q);
        q = h.self;
        NameEntryState_Dtor(q + 0x2A8, 2);
        CharTable_Dtor(c, 2);
        q = h.self;
        FileBuf_Dtor(q + 0x280, 2);
        ScrollBar_Dtor(a, 2);
        q = h.self;
        PopupDialog_Dtor(q + 0xC0, 2);
        Layout_Delete(l, 2);
        q = h.self;
        NameEntryRes_Dtor(q + 0x48, 2);
        q = h.self;
        Task_Dtor(q, 0);
        q = h.self;
        g = h.flags;
        if (g & 1)
            Mem_Free(q);
    }
}
