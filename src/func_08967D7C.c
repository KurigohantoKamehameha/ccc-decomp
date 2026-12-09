typedef struct O O;
struct O
{
  char p[0x1F4];
  int f1F4;
  int f1F8;
  int f1FC;
};
int func_0895C28C(void);
int func_08967D7C(struct O *o)
{
  short new_var;
  new_var = (!o->f1F8) && (!o->f1F8);
  if (o->f1F8 <= 0)
  {
    return 1;
  }
  if (!func_0895C28C())
  {
    if (new_var && (!o->f1F8))
    {
    }
    return 0;
  }
  o->f1F8 = 0;
  o->f1F4 = 0;
  o->f1FC = 0;
  return 1;
}
