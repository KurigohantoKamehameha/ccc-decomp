/* 0x08841498 — matches SNC 1.2.7503.0 -O2 CPP. Hand draft tuned by decomp-permuter. */
extern "C" {

typedef struct F F;
struct F
{
  char pad[0x110];
  int f;
  int g;
  int h;
  int i;
};
extern void func_08841498(struct F *s, unsigned char on, int v)
{
  int new_var;
  int new_var2;
  if (on)
  {
    s->f |= 1;
  }
  else
  {
    new_var2 = 2;
    s->f |= new_var2;
  }
  new_var = s->f;
  s->f = new_var;
  s->h = v;
  s->g = 0;
  s->i = 1;
}

}

