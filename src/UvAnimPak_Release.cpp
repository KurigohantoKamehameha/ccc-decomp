#include "game/uv_anim_pak.h"

extern "C" {
struct El {
    char p[0x1C];
    int data;
    char q[4];
};

extern char UvAnimData_Dtor[], CharaModelPak_ArrayDelete[];
void func_08988788(void *, int, int, void *, void *, int);
void File_Free(void *);
void Mem_Free(void *);

void UvAnimPak_Release(struct UvAnimPak *t)
{
    if (!t)
        return;
    if (t->refCount == 1) {
        if (t->anims) {
            int i;
            for (i = 0; i < t->count; i++)
                ((struct El *)t->anims)[i].data = 0;
            func_08988788(t->anims, -1, 0x24, UvAnimData_Dtor, CharaModelPak_ArrayDelete, 0);
        }
        if (t->file) {
            File_Free(*(void **)t->file);
            Mem_Free(t->file);
        }
        Mem_Free(t);
    } else if (t->refCount > 1)
        t->refCount--;
}
}
