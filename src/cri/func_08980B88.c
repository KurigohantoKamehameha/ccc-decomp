typedef struct S1 S1;
struct S1;
struct S1
{
  char pad0[0x4];
  signed char f4;
};
extern int func_08980B88(S1 *p0)
{
  int new_var;
  new_var = 1;
  return ((unsigned int) p0->f4) < new_var;
}
