extern "C" {

typedef struct V V;
typedef struct E E;
struct V
{
  float x;
  float y;
  float z;
  int w;
};
struct E
{
  int used;
  void *obj;
  char p0[0x50 - 8];
  struct V v;
  char p1[0x78 - 0x60];
  int id;
  char p2[0x9C - 0x7C];
  int val;
  char p3[0xAC - 0xA0];
  unsigned char dirty;
  char p4[0xC0 - 0xAD];
};
extern struct E *D_08B64450;
extern void CharaPackEntry_SetAlias(struct E *, void *);
extern void func_08814E60(int id, void *a)
{
  for (int i = 0; i < 50; i++)
  {
    struct E *e = &D_08B64450[i];
    if (e->used && (e->id == id))
    {
      CharaPackEntry_SetAlias(e, a);
 do { } while (0);
      return;
    }
  }

}

}
