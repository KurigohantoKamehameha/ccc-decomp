/* 0x088C6070 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct Q Q;
struct Q
{
  int a;
  unsigned char b;
  unsigned char c;
  char p[2];
};
extern void func_088C6070(struct Q *q, int v, unsigned char b)
{
  for (int i = 0; i < 16; i++, q++)
  {
    if (!q->c)
    {
      q->a = v;
      q->b = b;
      q->c = 1;
 do { } while (0);
      return;
    }
  }

}

}

