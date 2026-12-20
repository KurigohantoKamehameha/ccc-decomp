#include "game/funcs.h"
struct S0 { char pad0[0x1BC0]; int f1BC0; char pad1BC4[0x40]; void *f1C04; };
extern int D_08A2C498;
int __vec_delete();
int func_0880B690();
int func_0880F4B8();
int func_08810698();
int func_08813004();
int func_088130C4();
int func_088E3BD8();
int func_088FB1C4();
int func_0893A76C();
int func_08954C00();

void Actor_Dtor(struct S0 *param_1,unsigned int param_2)

{
  if (param_1 != (void *)0x0) {
    param_1->f1C04 = &D_08A2C498;
    if (param_1->f1BC0 != (void *)0x0) {
      func_08954C00(param_1->f1BC0);
      param_1->f1BC0 = 0;
    }
    func_0880B690(param_1);
    __vec_delete((int)param_1 + 0xae0,4,0x420,(int)func_088E3BD8,0, 0);
    func_0880F4B8((int)param_1 + 0x8d0,2);
    func_08813004((void *)((int)param_1 + 0x8c0),2);
    func_08810698((void *)((int)param_1 + 0x630),2);
    func_088130C4((void *)((int)param_1 + 0x620),2);
    func_088FB1C4((void *)((int)param_1 + 0x3f0),2);
    if ((int)param_1 + 0x260 != 0) {
      func_0893A76C((int)param_1 + 0x260,2);
    }
    func_0893A76C((int)param_1 + 0x100,2);
    if ((param_2 & 1) != 0) {
      Mem_Free(param_1);
    }
  }
}
