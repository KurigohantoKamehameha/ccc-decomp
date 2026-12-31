#include "game/ref.h"
#include "game/addr.h"
#include "game/unsized.h"
struct Params
{
  int model;
  int drive;
};
struct Config
{
  REF_FUNCTION(void, lock, (void));
  int f04;
  REF_FUNCTION(void, wait, (void));
  REF(void) waitArg;
  REF_FUNCTION(void, wake, (void));
  REF(void) wakeArg;
  REF(const char) name;
  int f1C[4];
  int stack;
  int priority;
};
struct Server
{
  int f00[8];
  int changed;
  int f24[8];
  REF(void) thread;
  REF(void) cond;
  int condWork[18];
  int f94;
  int f98;
  int f9C;
  int fA0;
  float fA4;
  int fA8;
  int drive;
  int model;
};
extern int D_08AF28B8;
extern struct Server D_08AF28BC;
extern float D_08A2740C;
extern const char D_08A25678[UNSIZED];
extern const char D_08A256C0[UNSIZED];
extern const char D_08A25664[UNSIZED];
extern const char D_08A2570C[UNSIZED];
extern void func_089848EC(int, const char *);
extern void func_08985D2C(void);
extern void func_08984668(void *, int);
extern int func_0898618C(void);
extern void func_08985BF0(void);
extern void func_08985C48(void);
extern void func_08985C10(void);
extern void func_08985C2C(void);
extern void func_08985D00(void);
extern void *criCond_Create(void *, int);
extern void *func_089853F4(void *, int, struct Config *);
extern void func_0898589C(void);
extern void func_089855A4(void *, int);
void func_089856A8(struct Params *params, void *work, int size)
{
  int priority = 0x11;
  struct Server *server = &D_08AF28BC;
  struct Config config;
  if (D_08AF28B8 != 0)
  {
    if (server->model != params->model)
    {
      func_089848EC(0, D_08A25678);
      return;
    }
    if ((server->model == 0) && (server->drive != params->drive))
    {
      func_089848EC(0, D_08A256C0);
      return;
    }
  }
  else
  {
    func_08985D2C();
    func_08984668(server, 0xB4);
    server->changed = 0;
    server->model = params->model;
    if (params->model == 0)
    {
      func_08984668(&config, 0x34);
      config.name = D_08A25664;
      config.lock = func_08985BF0;
      if (params->drive == 1)
      {
        server->f94 = priority;
        server->fA4 = D_08A2740C;
        server->f98 = func_0898618C();
        config.wake = 0;
        config.waitArg = server;
        config.wait = func_08985C48;
        config.wakeArg = 0;
      }
      else
        if (params->drive == 0)
      {
        server->cond = criCond_Create(server->condWork, 0x48);
        config.wait = func_08985C10;
        config.waitArg = server->cond;
        config.wake = func_08985C2C;
        config.wakeArg = server->cond;
      }
      else
        if (params->drive == 2)
      {
        config.wait = func_08985D00;
        config.wake = 0;
        config.waitArg = server;
        config.wakeArg = 0;
      }
      config.stack = 0x2000;
      config.priority = 0x16;
      server->drive = params->drive;
      server->fA8 = 0;
      server->thread = func_089853F4(work, size, &config);
      if (server->thread == 0)
      {
        func_089848EC(0, D_08A2570C);
        func_0898589C();
        return;
      }
      func_089855A4(server->thread, 0x16);
    }
  }
  D_08AF28B8++;
}
