extern "C" {

typedef unsigned char u8;
typedef struct Ent
{
  int f0;
  int f4;
  int f8;
  int fC;
  int f10;
  int f14;
  int f18;
  int f1C;
  int f20;
  int f24;
  u8 f28;
  u8 pad[3];
} Ent;
typedef struct V4
{
  float x;
  float y;
  float z;
  float w;
} V4;
typedef struct Cam
{
  char pad[0x2B0];
  V4 v;
} Cam;
typedef struct Obj
{
  char pad[0x160];
  int f160;
} Obj;
typedef struct Slot
{
  int f0;
  Obj *f4;
  int f8;
  int fC;
} Slot;
void func_088E4AC0(int a, int b, float x, float y);
typedef struct S5
{
  char pad[0x28];
  int f28;
  char pad2[0x5D8 - 0x2C];
  int f5D8;
} S5;
typedef struct Sc
{
  int f0;
  int f4;
  char pad[0x14];
  int f1C;
} Sc;
int func_0893BC0C(int a, Sc *s)
{
  int r = 1;
  unsigned long new_var;
  new_var = s->f1C;
  if (s->f4 != (-1))
  {
    if (1)
    {
      func_088E4AC0(new_var, 0, 0.0f, 0.0f);
    }
  }
  return r;
}

}
