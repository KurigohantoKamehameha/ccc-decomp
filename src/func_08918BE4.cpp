extern "C" {

typedef int s32;
typedef signed char s8;
int func_08918C88(void *);
int func_08918CC0(void *);
s32 func_08918BE4(void *arg0, s32 arg1)
{
  int new_var;
  new_var = 0;
  func_08918C88(arg0);
  *((s32 *) (((s8 *) arg0) + 4)) = (s32) ((*((s32 *) (((s8 *) arg0) + 4))) | arg1);
  func_08918CC0(arg0);
  return new_var;
}

}
