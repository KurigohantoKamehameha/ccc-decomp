/* 0x0897F2EC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-strict-aliasing. */

typedef struct W W;
extern int D_08AF2544;
extern void *D_08AF2548;
extern int D_08AF254C;
extern char D_08A24438[1];
extern char D_08A24444[1];
extern char D_08A24498[1];
extern char D_08A244F8[1];
void func_089848EC(int, const char *);
void func_08984A78(int, const char *, int);
void *func_08984DC8(void *, int);
int func_0897FE64(void *);
int func_0897F3F8(void *);
struct W
{
  void *f0;
  void *f4;
  int f8;
  char p0[0x28 - 0xC];
  char f28[0x88 - 0x28];
  int f88;
  char p1[0xAB - 0x8C];
  unsigned char fAB;
  char p2[0xC8 - 0xAC];
  char fC8[4];
};
int criFsWriter_Create(struct W **out)
{
  struct W *s;
  char *new_var;
  if (out == 0)
  {
    func_08984A78(0, D_08A24438, -2);
    return -2;
  }
  *out = 0;
  if (D_08AF2544 == 0)
  {
    func_089848EC(0, D_08A24444);
    return -1;
  }
  s = func_08984DC8(D_08AF2548, 0);
  if (s == 0)
  {
    func_089848EC(0, D_08A24498);
    return -1;
  }
  new_var = s->fC8;
  s->f88 = func_0897FE64(s->f28);
  if (s->f88 == 0)
  {
    func_08984A78(0, D_08A244F8, -3);
    func_0897F3F8(s);
    return -3;
  }
  s->f0 = D_08AF2548;
  s->f4 = new_var;
  s->f8 = D_08AF254C;
  s->fAB = 1;
  *out = s;
  return 0;
}

