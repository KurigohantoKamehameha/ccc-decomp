#include "game/layout.h"

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
typedef s32 M2C_UNK;
void StaffRoll_Close(void);
void StaffRoll_CallState(void *, int);
M2C_UNK Layout_Update(Layout *);
void StaffRoll_Update(s32 arg0)
{
  int new_var;
  StaffRoll_CallState(arg0 + 0x110, arg0);
  Layout_Update((Layout *)(arg0 + 0x50));
  new_var = 0x124;
  Layout_Update((Layout *)(arg0 + 0xB0));
  if ((*((u8 *) (((s8 *) (arg0 + new_var)) + 1))) == 1)
  {
    StaffRoll_Close();
  }
}
