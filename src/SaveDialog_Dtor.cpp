#include "game/save_dialog.h"
#include "game/heap_funcs.h"
#include "game/mem_funcs.h"
#include "game/save_dialog_funcs.h"

struct Holder {
    int flags;
    SaveDialog *self;

    Holder(SaveDialog *s, int f)
    {
        self = s;
        flags = f;
    }
};

void SaveDialog_Dtor(SaveDialog *self, int flags)
{
    int g = flags;
    SaveDialog *q = self;
    if (q) {
        Holder h(q, g);
        void *heap = Heap_Get(3);
        q = h.self;
        Heap_FreeOrFail(heap, q->info);
        SaveDialog_FreeIcons(h.self);
        q = h.self;
        g = h.flags;
        if (g & 1)
            Mem_Free(q);
    }
}
