#include "game/ref.h"
#include "game/addr.h"

struct Config
{
  int f0;
  int f4;
  int f8;
  int fC;
  int f10;
  int f14;
  int priority;
  int f1C;
  int f20;
  int f24;
  int f28;
  int stack;
  int f30;
};
struct Server
{
  struct Config config;
  REF(void) thread;
  char pad38[0x10];
  char work[0x48];
};
extern void *memset(void *, int, UAddr);
extern int func_089855C0(void);
extern void *criThread_Create(void *, int, int, int (*)(void), void *, Addr);
struct Server *func_089853F4(void *work, int size, struct Config *in)
{
  struct Config config = *in;
  struct Server *server = (struct Server *)(((UAddr)work + 7) & ~7);
  char *threadWork;
  memset(work, 0, size);
  in = &config;
  threadWork = server->work;
  server->config = *in;
  server->thread = criThread_Create(threadWork, 0x48, in->stack, func_089855C0, server, in->priority);
  return server->thread != 0 ? server : 0;
}
