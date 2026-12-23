#include "game/funcs.h"
#include "game/protos.h"
typedef struct O { unsigned int flags; char p4[0xC]; char m10[0x2E0 - 0x10]; void *a; void *b; } O;
extern void Edram_Delete(void *);
extern void Camera_Dtor(void *, int);
void Shadow_Delete(O *o)
{
    if (o->b) {
        if (o->flags & 2) Edram_Delete(o->b);
        else Mem_FreeHeap3(o->b);
    }
    if (o->a) Mem_FreeHeap3(o->a);
    if (o) {
        Camera_Dtor(o->m10, 2);
        Mem_Free(o);
    }
}
