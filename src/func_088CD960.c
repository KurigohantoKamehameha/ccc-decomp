typedef int s32;
int Layout_IsMotionEnd(void *);
int func_088B8838(void *, int);
extern s32 D_08A29338;
void func_088CD960(s32 arg0)
{
  void *temp_s1;
  temp_s1 = arg0 + 0xB0;
  if (func_088B8838(temp_s1, D_08A29338) != 0)
  {
 do { Layout_IsMotionEnd(arg0 + 0x50); } while (0);
    return;
  }
  Layout_IsMotionEnd(temp_s1);
}
