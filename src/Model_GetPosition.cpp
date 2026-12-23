extern "C" {

typedef struct B B;
typedef struct S S;
struct B
{
  char pad[0x70];
  char v[12];
};
struct S
{
  struct B *b;
};
extern void sceVfpuMemcpy(void *, const void *, unsigned);
extern void *Model_GetPosition(struct S *s, void *dst)
{
  int new_var;
  new_var = 0x40;
  sceVfpuMemcpy(dst, (((char *) s->b) + new_var) + 0x30, 12);
  return dst;
}

}
