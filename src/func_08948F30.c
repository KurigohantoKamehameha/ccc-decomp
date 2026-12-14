typedef struct T0
{
  signed char pad0[0xC8];
  short fC8;
  short fCA;
  signed char padCC[0x172];
  short f23E;
} T0;
typedef struct T1 { char pad[0xF4]; int fF4; } T1;
extern unsigned char D_08AF08AC;
extern int D_08AF08B0;
void func_08953420(void *, int, int, int);
int func_08944860(void *);
void func_089497F8(T0 *, int);
int func_0894D86C(int);
void func_0894926C(T0 *, int, int, int);
void func_08948F30(T0 *p0, T1 *p1, void *p2)
{
  unsigned int n = 0;
  int m = 0;
  int k;
  if (p0->fC8 >= 0)
  {
    func_08953420(p2, p0->fC8, 0, p1->fF4);
    n = 1;
  }
  if (p0->fCA >= 0)
  {
    if (n == 0) m = 1;
    n = (n + 1) & 0xFF;
  }
  func_089497F8(p0, func_08944860(&p0->pad0[0xC0]));
  if (D_08AF08AC != n) D_08AF08AC = n;
  if (D_08AF08B0 != m) D_08AF08B0 = m;
  k = func_0894D86C(p0->f23E);
  func_0894926C(p0, n, p0->f23E & 0xFFFF, k);
}
