#include "game/funcs.h"
extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void DList_Init(void *);
unsigned int DList_InsertAfter(void *, void *);
extern M2C_UNK D_08B64968;
inline s8 *inline_fn(void *arg0)
{
  return (s8 *) arg0;
}

void func_08817E04(s32 arg0, s32 arg1, s32 arg2)
{
  void *temp_s1;
  void *temp_v0;
  temp_v0 = Mem_New(0x18);
  *((s32 *) (((s8 *) temp_v0) + 0)) = arg0;
  *((s32 *) (((s8 *) temp_v0) + 4)) = arg1;
  temp_s1 = (void *) (inline_fn(temp_v0) + 0xC);
  *((s32 *) (((s8 *) temp_v0) + 8)) = arg2;
  DList_Init(temp_s1);
  *((void **) (((s8 *) temp_v0) + 0xC)) = temp_v0;
  DList_InsertAfter(&D_08B64968, temp_s1);
}

}
