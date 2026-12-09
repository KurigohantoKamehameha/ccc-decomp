typedef struct Th Th;
struct Th
{
  int id;
};
extern unsigned char D_08A29A9C;
extern struct Th *D_08A29A98;
extern char D_089BE8AC[1];
extern char func_089116C8[];
int sceKernelCreateThread(char *, void *, int, int, int, void *);
int sceKernelStartThread(int, int, void *);
int func_0891149C(void)
{
  int new_var2;
  int new_var;
  struct Th *new_var3;
  D_08A29A9C = 1;
  new_var2 = sceKernelCreateThread(D_089BE8AC, func_089116C8, 0x11, 0x1000, 0, 0);
  new_var3 = D_08A29A98;
  new_var3->id = new_var2;
  if (new_var3->id < 0)
  {
    return -1;
  }
  new_var = new_var3->id;
  if (sceKernelStartThread(new_var, 0, 0))
  {
    return -1;
  }
  return 0;
}
