extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void func_0883CBEC(int);
int func_0883CD00(void);
void func_0883CD78(int);
void func_0883CDA8(int);
M2C_UNK func_0884E61C(void *);
extern void *D_08A286B8;
extern M2C_UNK D_FFFFFF;
void func_08838408(void *arg0)
{
  int new_var;
  s32 temp_v0;
  if ((*((s32 *) (((s8 *) arg0) + 0x34C))) == 5)
  {
    temp_v0 = func_0883CD00();
    new_var = 0xF4;
    if (temp_v0 == 1)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) arg0) + new_var)))) + 0x1144)) = 0;
    }
    else
      if (temp_v0 == 2)
    {
      *((s32 *) (((s8 *) (*((void **) (((s8 *) ((void *) (((s8 *) arg0) + new_var))) + 4)))) + 0x1144)) = 0;
      *((s32 *) (((s8 *) arg0) + 0x348)) = (s32) ((*((s32 *) (((s8 *) arg0) + 0x348))) | 0x10);
    }
    func_0883CD78(0);
    func_0883CDA8(0);
    func_0883CBEC(0);
    func_0884E61C(arg0);
    *((s32 *) (((s8 *) D_08A286B8) + 4)) = 0;
    *((s32 *) (((s8 *) D_08A286B8) + 0)) = 5;
    *((s32 *) (((s8 *) D_08A286B8) + 8)) = -1;
    *((M2C_UNK **) (((s8 *) D_08A286B8) + 0xC)) = &D_FFFFFF;
    *((s32 *) (((s8 *) D_08A286B8) + 0x14)) = -1;
  }
}

}
