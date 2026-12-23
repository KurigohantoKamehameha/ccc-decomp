extern "C" {

typedef struct Q Q;
struct Q
{
  int a;
  unsigned char b;
  unsigned char c;
  char p[2];
};
extern void MinimapFlags_Add(struct Q *q, int v, unsigned char b)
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
