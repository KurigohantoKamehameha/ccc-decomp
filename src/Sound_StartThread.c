typedef struct Th Th;
struct Th
{
  int id;
};
extern unsigned char D_08A29A9C;
extern struct Th *D_08A29A98;
extern char D_089BE8AC[1];
extern char SeVoice_ThreadMain[];
int sceKernelCreateThread(char *, void *, int, int, int, void *);
int sceKernelStartThread(int, int, void *);
int Sound_StartThread(void)
{
  int created;
  int id;
  struct Th *t;
  D_08A29A9C = 1;
  created = sceKernelCreateThread(D_089BE8AC, SeVoice_ThreadMain, 0x11, 0x1000, 0, 0);
  t = D_08A29A98;
  t->id = created;
  if (t->id < 0)
  {
    return -1;
  }
  id = t->id;
  if (sceKernelStartThread(id, 0, 0))
  {
    return -1;
  }
  return 0;
}
