extern "C" {

typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0xE8];
  int fE8;
};
extern int Flag_SetObjTaken(int, int);
extern void FieldObj_SetTakenFlag(S1 *p0)
{
  int new_var;
  new_var = -1;
  if (p0->fE8 == new_var)
  {
    return;
  }
  Flag_SetObjTaken(p0->fE8, new_var);
  return;
}

}
