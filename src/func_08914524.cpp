extern "C" {

typedef int s32;
typedef signed char s8;
typedef s32 M2C_UNK;
void func_0890E8CC(void *, int, int);
s32 SaveDialog_Start(void *);
extern M2C_UNK D_08B64380;
void func_08914524(void *arg0)
{
  unsigned char new_var2;
  int new_var;
  new_var = 0;
  if (SaveDialog_Start((void *) (((s8 *) arg0) + 0x48)) != new_var)
  {
    *((s8 *) (((s8 *) arg0) + 0x690)) = 1;
    func_0890E8CC(&D_08B64380, new_var2 = new_var, new_var);
  }
}

}
