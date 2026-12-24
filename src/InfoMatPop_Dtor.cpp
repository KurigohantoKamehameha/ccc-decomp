#include "game/layout.h"
#include "game/info_mat_pop.h"
#include "game/file_buf_funcs.h"
#include "game/info_mat_pop_funcs.h"
#include "game/info_mat_pop_state_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/info_mat_pop_globals.h"
extern "C" void __vec_delete(void *, int, int, void *, int, int);

void InfoMatPop_Dtor(InfoMatPop *pop, int f)
{
    if (pop) {
        pop->vtable = (void *)InfoMatPop_vtable;
        FileBuf_Dtor((int)((char *)&pop->text), 2);
        InfoMatPopState_Dtor(((char *)&pop->state), 2);
        __vec_delete(((char *)&pop->icons), 4, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&pop->layout, 2);
        Task_Dtor((Task *)pop, 0);
        if (f & 1)
            Mem_Free(pop);
    }
}
