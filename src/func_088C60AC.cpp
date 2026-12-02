/* 0x088C60AC — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct Q Q;
struct Q
{
  int a;
  unsigned char b;
  unsigned char c;
  char p[2];
};
extern void func_088C60AC(struct Q *q, int v)
{
  for (int i = 0; i < 16; i++, q++)
  {
    if ((!q->c) && (q->a == v))
    {
 do { } while (0);
      q->b = 0;
      q->c = 0;
 do { return; } while (0);
    }
  }

}

}

