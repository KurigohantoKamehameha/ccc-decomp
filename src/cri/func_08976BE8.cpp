#include "game/ref.h"

struct S { char pad[0x4]; REF(void) v; };
extern "C" long long func_0898505C(void*, char*, long long, char*, long long);
extern "C" long long func_08976BE8(S* s, char* source, long long size, char* output, long long capacity){ return func_0898505C(s->v, source, size, output, capacity); }
