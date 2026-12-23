#include "game/movie_audio.h"

struct S2;
struct S3;

struct S2 { int f0[1]; };
struct S3 { int f0; };
extern "C" int MovieAudio_GetTime(MovieAudio* p0, S3* p1){ int ret; p1->f0 = ((S2 *)p0->work)->f0[p0->readIndex]; ret = 0x0; return ret; }
