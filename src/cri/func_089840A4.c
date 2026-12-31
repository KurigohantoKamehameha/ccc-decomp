#include "game/ref.h"

void func_08984614(void*, int, const void*, int);
struct S { REF(char) f0; int f4; long long f8; long long f10; };
int func_089840A4(struct S* s, long long off, long long n, void* dst, long long size){
 long long lim, cnt;
 s->f10 = 0;
 lim = size; if (size >= n) lim = n;
 cnt = s->f8 - off; if (cnt >= lim) cnt = lim;
 if (cnt > 0) { func_08984614(dst, (int)size, s->f0 + (int)off, (int)cnt); s->f10 = cnt; }
 return 0; }
