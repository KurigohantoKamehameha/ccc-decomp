struct Info { int size; char name[32]; int attr; int init; int cur; int nwait; };
struct O { int f0; int id; };
int sceKernelReferEventFlagStatus(int, struct Info *);
int MovieVideo_IsPaused(struct O *o){ struct Info info; int r; info.size = sizeof(info); r = 0; sceKernelReferEventFlagStatus(o->id, &info); if (info.cur == 1) r = 1; return r; }
