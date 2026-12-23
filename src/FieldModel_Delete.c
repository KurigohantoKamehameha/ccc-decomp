#include "game/funcs.h"
typedef struct O { void *f0; char pad[0x20]; char f24[0x24]; char f48[8]; char f50[8]; char f58[0xC]; void *f64; char pad2[8]; char f70[4]; } O;
void func_088FAAE0(void *); void MaterialAnim_Release(void *); void Motion_Release(void *);
void Motion_Dtor(void *, int); void Heap3_Delete(void *); void FieldModelInstance_Dtor(void *, int);
void func_08988788(void *, int, int, void *, void *, int);
void __vec_delete(void *, int, int, void *, int, int);
void func_088E3BD8(void *, int); void MaterialAnim_Dtor(void *, int); void func_088FAA88(void *, int); void UvAnimData_Dtor(void *, int);
void FieldModel_Delete(O *o)
{
    if (o == 0) return;
    func_088FAAE0(o->f48);
    MaterialAnim_Release(o->f58);
    Motion_Release(o->f50);
    func_088FAAE0(o->f48);
    if (o->f64) func_08988788(o->f64, -1, 8, Motion_Dtor, Heap3_Delete, 0);
    if (o->f0) __vec_delete(o->f0, -1, 0x240, FieldModelInstance_Dtor, 1, 0);
    func_088E3BD8(o->f70, 2);
    MaterialAnim_Dtor(o->f58, 2);
    Motion_Dtor(o->f50, 2);
    func_088FAA88(o->f48, 2);
    UvAnimData_Dtor(o->f24, 2);
    Mem_Free(o);
}
