/* 0x08983CEC — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */

typedef struct N N;
extern char D_08A24B70[1];
extern char D_08A24B94[1];
extern char D_08A24BC8[1];
void func_089848EC(int, const char *);
struct N
{
  int f0;
  int f4;
  char *f8;
  void *fC;
  char *f10;
};
struct N *criCheap_Create(void *mem, int size, int mode)
{
  struct N *h = (struct N *) ((((unsigned) mem) + 7) & (~7));
  char *end = (((char *) mem) + size) - 1;
  char *first;
  if (h == 0)
  {
    func_089848EC(0, D_08A24B70);
    return 0;
  }
  if ((((char *) h) + (sizeof(struct N))) >= end)
  {
    if (mode == 1)
    {
      func_089848EC(1, D_08A24B94);
    }
    else
      if (mode != 2)
    {
      func_089848EC(0, D_08A24BC8);
    }
    return 0;
  }
  h->f8 = ((char *) h) + (sizeof(struct N));
  h->fC = mem;
  h->f10 = end;
  h->f0 = 0;
  h->f4 = 0;
  return h;
}

