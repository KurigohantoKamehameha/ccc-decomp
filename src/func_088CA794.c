typedef struct E E;
typedef struct O O;
struct E
{
  char p[0x7C];
  int f7C;
  char q[0x90 - 0x80];
};
struct O
{
  char p[0x304];
  struct E *f304;
  int f308;
};
int Flag_Get(int);
struct E *func_088CA794(struct O *o, int i)
{
  if ((i >= 0) && (i < o->f308))
  {
    struct E *e = &o->f304[i];
    if ((e->f7C >= 0) && (!Flag_Get(e->f7C)))
    {
      if (o->f308)
      {
        return 0;
      }
      else
      {
        return 0;
        if (i)
        {
        }
      }
    }
 dummy_label_701781: ;
    return e;
  }
  return (i < o->f308) * 0;
}
