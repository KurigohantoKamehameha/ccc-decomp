typedef int s32;
typedef signed char s8;
int Layout_GetPart(void *, int);
int func_088B8A24(void *, int);
extern s32 D_08A29364;
extern s32 D_08A29368;
void func_088B75CC(s32 arg0, s32 arg1, unsigned int arg2)
{
  s32 *temp_v0_2;
  s32 temp_v0;
  void *temp_v0_3;
  temp_v0 = func_088B8A24((void *) arg0, arg1);
  if (temp_v0 != 0)
  {
    *((s32 *) (((s8 *) temp_v0) + 0x20)) = (s32) ((*((s32 *) (((s8 *) temp_v0) + 0x20))) & (~arg2));
    if (arg2 & D_08A29364)
    {
      temp_v0_2 = Layout_GetPart((void *) arg0, arg1);
      *temp_v0_2 &= ~0x200;
    }
    if (arg2 & D_08A29368)
    {
      temp_v0_3 = Layout_GetPart((void *) arg0, arg1);
      *((s32 *) (((s8 *) temp_v0_3) + 8)) = (s32) ((*((s32 *) (((s8 *) temp_v0_3) + 8))) & (~0x100));
    }
  }
}
