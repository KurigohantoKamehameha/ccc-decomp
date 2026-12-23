#include "game/funcs.h"
#include "game/protos.h"
typedef struct X X;
typedef struct O O;
struct X
{
  char p[0x1C];
  int *f1C;
};
struct O
{
  char p[0x48];
  struct X *f48;
  char q[4];
  int f50;
  int f54;
  int f58;
  char r[0x68 - 0x5C];
  int f68;
  char f6C[4];
};
extern char D_089BD6A0[1];
extern char D_089BD6BC[1];
extern char D_089BD6D8[1];
void Path_GetFileName(char *, char *);
int sprintf(char *, const char *, ...);
void *memset(void *, int, unsigned int);
void Mob_MoveRootParts(void *, float *);
void Mob_SetPriority(void *, int);
void IfModel_LoadAssets2(struct O *o)
{
  float *pos;
  char name[256];
  char path[256];
  float v[4];
  v[0] = 240.0f;
  v[1] = 136.0f;
  v[2] = 0.0f;
  pos = v;
  Path_StripExt(o->f6C, name);
  Path_GetFileName(name, name);
  sprintf(path, D_089BD6A0, name);
  TexBank_Load(path, o->f50, 0);
  memset(path, 0, 0xFF);
  sprintf(path, D_089BD6BC, name);
  LayoutRes_Load(path, o->f54, 1);
  memset(path, 0, 0xFF);
  sprintf(path, D_089BD6D8, name);
  ResTable_Add(path, o->f58);
  Mob_MoveRootParts(LayoutRes_Get(o->f54, 1), pos);
  Mob_SetFrame(LayoutRes_Get(o->f54, 1), o->f50);
  Mob_SetPriority(LayoutRes_Get(o->f54, 1), o->f68);
  o->f48 = Mob_CreateOrFail(1, LayoutRes_Get(o->f54, 1), -1, 0, 0);
  *o->f48->f1C = 0x1C;
  if (o->f48)
  {
    *o->f48->f1C = 0x1C;
  }
}
