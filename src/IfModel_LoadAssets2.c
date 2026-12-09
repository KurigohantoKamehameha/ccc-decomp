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
void func_088E4210(void *, char *);
void func_088E430C(char *, char *);
int sprintf(char *, const char *, ...);
int TexBank_Load(char *, int, int);
void *memset(void *, int, unsigned int);
void *LayoutRes_Load(char *, int, int);
void *func_088E5674(char *, int);
void *LayoutRes_Get(int, int);
void func_088E4E24(void *, float *);
void func_088E4AE0(void *, int);
void func_088E4C00(void *, int);
struct X *func_088E5858(int, void *, int, int, void *);
void IfModel_LoadAssets2(struct O *o)
{
  float *new_var;
  char name[256];
  char path[256];
  float v[4];
  v[0] = 240.0f;
  v[1] = 136.0f;
  v[2] = 0.0f;
  new_var = v;
  func_088E4210(o->f6C, name);
  func_088E430C(name, name);
  sprintf(path, D_089BD6A0, name);
  TexBank_Load(path, o->f50, 0);
  memset(path, 0, 0xFF);
  sprintf(path, D_089BD6BC, name);
  LayoutRes_Load(path, o->f54, 1);
  memset(path, 0, 0xFF);
  sprintf(path, D_089BD6D8, name);
  func_088E5674(path, o->f58);
  {
    void *l = LayoutRes_Get(o->f54, 1);
    func_088E4E24(l, new_var);
  }
  func_088E4AE0(LayoutRes_Get(o->f54, 1), o->f50);
  func_088E4C00(LayoutRes_Get(o->f54, 1), o->f68);
  o->f48 = func_088E5858(1, LayoutRes_Get(o->f54, 1), -1, 0, 0);
  *o->f48->f1C = 0x1C;
  if (o->f48)
  {
    *o->f48->f1C = 0x1C;
  }
}
