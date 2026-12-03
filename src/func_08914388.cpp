extern "C" {

typedef int s32;
typedef signed char s8;
typedef unsigned char u8;
void func_08914454(void *, int);
int func_0891456C(void *);
void SaveDialog_Finish(void *);
int func_089153CC(void *, volatile unsigned char);
void func_08914388(void *arg0)
{
  void *temp_s1;
  if ((*((u8 *) (((s8 *) arg0) + 0x690))) != 0)
  {
    temp_s1 = (void *) (((s8 *) arg0) + 0x48);
    SaveDialog_Finish(temp_s1);
    if ((*((u8 *) (((s8 *) arg0) + 0x50))) == 0)
    {
      func_0891456C(arg0);
      if ((func_089153CC(temp_s1, 1) == 2) && ((*((s32 *) (((s8 *) arg0) + 0x620))) == 1))
      {
        func_08914454(arg0, *((s32 *) (((s8 *) arg0) + 0x68C)));
      }
    }
  }
}

}
