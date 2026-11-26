/* 0x0897D34C — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float. */
int func_08978A30(int, int, long long, long long, int, long long, int); int func_08978A68(int, int, long long, long long, int, long long, int, int, long long);
struct S { char p0[8]; int f8; char p1[0x24]; long long f30; int f38; char p2[0x6A - 0x3C]; signed char f6A; };
int func_0897D34C(struct S* s, int x, int y, long long b, long long c, int d, long long e){
 if (s->f6A) return func_08978A68(x, y, b, c, d, e, s->f38, s->f8, s->f30);
 return func_08978A30(x, y, b, c, d, e, s->f38); }
