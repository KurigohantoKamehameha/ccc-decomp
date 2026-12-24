#include "game/layout.h"
#include "game/sg_dir.h"
#include "game/file_buf_funcs.h"
#include "game/layout_funcs.h"
#include "game/mem_funcs.h"
#include "game/sg_dir_funcs.h"
#include "game/sg_dir_state_funcs.h"
#include "game/surface_funcs.h"
#include "game/task_funcs.h"
#include "game/sg_dir_globals.h"
extern "C" void __vec_delete(void *, int, int, void *, int, int);

void SgDir_Dtor(SgDir *dir, int f)
{
    if (dir) {
        dir->vtable = (void *)SgDir_vtable;
        FileBuf_Dtor((int)((char *)&dir->text), 2);
        SgDirState_Dtor(((char *)&dir->state), 2);
        __vec_delete(((char *)&dir->icons), 4, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(&dir->layout, 2);
        Task_Dtor((Task *)dir, 0);
        if (f & 1)
            Mem_Free(dir);
    }
}
