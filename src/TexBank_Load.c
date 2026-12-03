typedef unsigned int undefined4;
typedef unsigned int uint;
int func_088F0388();
int func_088F03DC();
int func_088F0454();
int func_088F1120();
undefined4 TexBank_Load(char *param_1, int param_2, uint param_3)
{
  int new_var;
  short new_var2;
  void *pvVar1;
  int *piVar2;
  int local_20;
 new_var2 = param_3 & 0xff; do { } while (0);
  new_var = func_088F03DC(param_2);
  pvVar1 = new_var;
  if (pvVar1 != ((void *) (0x0 ^ 0)))
  {
    return 1;
  }
  piVar2 = func_088F0454(&local_20);
  if (piVar2 == ((int *) 0x0))
  {
    return 0;
  }
  func_088F1120(param_1, piVar2, new_var2);
  func_088F0388(param_2, local_20);
  *piVar2 = param_2;
  return 1;
}
