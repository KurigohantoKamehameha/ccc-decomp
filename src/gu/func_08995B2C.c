/* 0x08995B2C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -frename-registers -fpsp-reassoc. */

typedef struct GuCtx
{
  unsigned int *start;
  unsigned int *stall;
  unsigned int *current;
  int fC;
  int f10;
  char pad0[128];
  int f94;
  int f98;
  int f9C;
  int fA0;
  int fA4;
  int scissor_enable;
  int sx0;
  int sy0;
  int sx1;
  int sy1;
  int fBC;
  int fC0;
  int fC4;
  int fC8;
  int fCC;
  int fD0;
  int fD4;
  int near_plane;
  int far_plane;
  int depth_offset;
  int fragment_2x;
  int tfx;
  int tcc;
  int proj;
  int mapmode;
  int fF8;
} GuCtx;
typedef struct GuState
{
  int inited;
  int f4;
  int display_on;
  int fC;
  int f10;
  unsigned int edram;
  int list0;
  int list1;
  int f20;
  int psm;
  int frame_width;
  int f2C;
  int disp_buffer;
  int depth_buffer;
  int depth_width;
  int f3C;
  int f40;
  unsigned int states;
  struct GuCtx *ctx;
  GuCtx contexts[5];
} GuState;
extern GuState D_08AF2C84;
inline static void sendCommandf(int cmd, float argument)
{
  union 
  {
    float f;
    unsigned int i;
  } t;
  t.f = argument;
  *(D_08AF2C84.ctx->current++) = (cmd << 24) | (t.i >> 8);
}

typedef struct 
{
  void (*cb)(int, void *);
  int f4;
  unsigned short arr[16];
  int idx;
  int ev;
} S;
extern S D_08AF2C54;
typedef struct 
{
  void (*signal_func)(int, void *);
  void *signal_arg;
  void (*finish_func)(int, void *);
  void *finish_arg;
} GeCb;
unsigned int sceGeEdramGetAddr(void);
void func_08998544(void);
int sceKernelCreateEventFlag(const char *, int, int, void *);
int sceKernelDeleteEventFlag(int);
int sceGeSetCallback(GeCb *);
int sceGeUnsetCallback(int);
int sceGeListEnQueue(const void *, void *, int, void *);
int sceGeListSync(int, int);
int sceGeDrawSync(int);
void func_08998490(int, void *);
void func_08998510(int, void *);
extern const char D_08A21290[1];
extern int D_08A26E40[1];
int func_08995B2C(void)
{
  GeCb cb;
  int r;
  if (D_08AF2C84.inited)
  {
    return 0x80000020;
  }
  D_08AF2C84.edram = sceGeEdramGetAddr();
  func_08998544();
  r = sceKernelCreateEventFlag(D_08A21290, 0x200, 1, 0);
  if (r < 0)
  {
    return r;
  }
  D_08AF2C54.ev = r;
  cb.signal_func = func_08998490;
  cb.signal_arg = &D_08AF2C54;
  cb.finish_func = func_08998510;
  cb.finish_arg = &D_08AF2C54;
  r = sceGeSetCallback(&cb);
  if (r < 0)
  {
    sceKernelDeleteEventFlag(D_08AF2C54.ev);
    D_08AF2C54.ev = -1;
    return r;
  }
  D_08AF2C84.f20 = r;
  r = sceGeListEnQueue(D_08A26E40, 0, -1, 0);
  if (r < 0)
  {
    sceKernelDeleteEventFlag(D_08AF2C54.ev);
    sceGeUnsetCallback(D_08AF2C84.f20);
    D_08AF2C84.f20 = (D_08AF2C54.ev = -1);
    return r;
  }
  D_08AF2C84.list0 = r;
  sceGeListSync(r, 0);
  sceGeDrawSync(0);
  D_08AF2C84.inited = 1;
  return 0;
}

