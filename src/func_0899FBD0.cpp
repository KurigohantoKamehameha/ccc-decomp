/* 0x0899FBD0 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" {

typedef struct V3 V3;
typedef struct V4 V4;
struct V3
{
  float x;
  float y;
  float z;
};
struct V4
{
  float x;
  float y;
  float z;
  float w;
};
extern void func_089987F0(struct V4 *, int);
extern void func_0899FBD0(int a, struct V3 *o)
{
  struct V4 t;
  struct V3 *new_var;
  struct V4 *new_var2;
  func_089987F0(&t, a);
  new_var2 = &t;
  new_var = o;
  new_var->x = t.x;
  o->y = (*new_var2).y;
  o->z = (*new_var2).z;
}

}


