#include "game/layout.h"
#include "game/sg_dir.h"
extern "C" char SgDir_vtable[1];
extern "C" void FileBuf_Dtor(void *, int);
extern "C" void Layout_Delete(void *, int);
extern "C" void Task_Dtor(void *, int);
extern "C" void __vec_delete(void *, int, int, void *, int, int);
extern "C" void SgDirState_Dtor(void *, int);
extern "C" void Surface_Dtor(void);
extern "C" void Mem_Free(void *);

extern "C" void SgDir_Dtor(struct SgDir *dir, int f)
{
    if (dir) {
        dir->vtable = (void *)SgDir_vtable;
        FileBuf_Dtor(((char *)&dir->text), 2);
        SgDirState_Dtor(((char *)&dir->state), 2);
        __vec_delete(((char *)&dir->icons), 4, 0x50, Surface_Dtor, 0, 0);
        Layout_Delete(((char *)&dir->layout), 2);
        Task_Dtor(dir, 0);
        if (f & 1)
            Mem_Free(dir);
    }
}
