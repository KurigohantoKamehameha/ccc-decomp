extern "C" {

typedef struct T T;
struct T
{
  char pad[0x200];
  unsigned char b;
};
extern struct T *Field_Get(void);
extern void func_08968A34(unsigned char a)
{
  unsigned short new_var2;
  struct T *t = Field_Get();
  unsigned char new_var;
  new_var = a;
  if (t)
  {
    new_var2 = new_var;
    t->b = new_var2;
  }
}

}
