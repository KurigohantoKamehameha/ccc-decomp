#include "game/layout.h"

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef s32 M2C_UNK;
void func_088AF710(void);
void StaffRoll_CallState(void *, int);
M2C_UNK Layout_Update(Layout *);
void func_088AF750(s32 arg0)
{
  int new_var;
  StaffRoll_CallState(arg0 + 0x110, arg0);
  Layout_Update((Layout *)(arg0 + 0x50));
  new_var = 0x124;
  Layout_Update((Layout *)(arg0 + 0xB0));
  if ((*((u8 *) (((s8 *) (arg0 + new_var)) + 1))) == 1)
  {
    func_088AF710();
  }
}
