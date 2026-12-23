extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0xE8];
  int fE8;
};
extern int func_08805E14(int, int);
extern void FieldObj_SetTakenFlag(S1 *p0)
{
  int new_var;
  new_var = -1;
  if (p0->fE8 == new_var)
  {
    return;
  }
  func_08805E14(p0->fE8, new_var);
  return;
}

}
