#include "game/layout.h"
#include "game/info_mat_pop.h"
extern "C" char InfoMatPop_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void Task_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void InfoMatPopState_Dtor(void *, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);

extern "C" void InfoMatPop_Dtor(struct InfoMatPop *pop, int f)
{
    if (pop) {
        pop->vtable = (void *)InfoMatPop_vtable;
        FileBuf_Dtor(((char *)&pop->text), 2);
        InfoMatPopState_Dtor(((char *)&pop->state), 2);
        __vec_delete(((char *)&pop->icons), 4, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(((char *)&pop->layout), 2);
        Task_Dtor(pop, 0);
        if (f & 1)
            Mem_Free(pop);
    }
}
