#include "game/movie_video.h"

struct S2;
struct S3;

struct S2 { int f0; };
struct S3 { int f0; };
extern "C" int sceKernelWaitSema(int, int, int);
extern "C" int sceKernelSignalSema(int, int);
extern "C" int MovieVideo_GetWindow(MovieVideo* p0, S2* p1, S3* p2){ sceKernelWaitSema(p0->sema, 0x1, 0); p1->f0 = p0->windowX; p2->f0 = p0->windowY; sceKernelSignalSema(p0->sema, 0x1); return 0; }
