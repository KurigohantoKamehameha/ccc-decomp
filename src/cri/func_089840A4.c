/* 0x089840A4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
void func_08984614(void*, int, const void*, int);
struct S { char* f0; int f4; long long f8; long long f10; };
int func_089840A4(struct S* s, int unused, long long off, long long n, void* dst, long long size){
 long long lim, cnt;
 s->f10 = 0;
 lim = size; if (size >= n) lim = n;
 cnt = s->f8 - off; if (cnt >= lim) cnt = lim;
 if (cnt > 0) { func_08984614(dst, (int)size, s->f0 + (int)off, (int)cnt); s->f10 = cnt; }
 return 0; }
