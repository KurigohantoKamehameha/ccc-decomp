/* 0x089777E0 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

typedef struct G G;
typedef struct T T;
struct G
{
  int p[3];
  int fC;
};
extern struct G *D_08AF1440;
struct T
{
  int f0;
  int f4;
  int f8;
  int fC;
};
unsigned int func_0897C1E8(int);
void func_0897C300(int, int *);
void func_0897AC98(int);
void func_08984F9C(int, struct T *);
struct T *func_089777E0(struct T *t, int force)
{
  int st;
  if (t->fC != 0)
  {
    if (force == 0)
    {
      func_0897C300(t->fC, &st);
      if (st == 1)
      {
        if (t->f8 == 1)
        {
          func_0897C1E8(t->fC);
          t->f8 = 2;
        }
        return t;
      }
    }
    else
    {
      func_0897C1E8(t->fC);
    }
    func_0897AC98(t->fC);
    t->fC = 0;
  }
  if (D_08AF1440->fC != 0)
  {
    func_08984F9C(D_08AF1440->fC, t);
  }
  return 0;
}

