/* 0x0897ABA4 — matches GCC 3.3.3 PSP build (tools/gcc33) -O2 -G0 -mabi=eabi -mlong32 -mgp32 -mno-abicalls -mips2 -mgas -msplit-addresses -mtune=r4000 -msingle-float -fno-if-conversion. */
typedef void (*CB)(int, int, int, int, int, long long, long long, int, long long, int, int); extern CB D_08AF14F0; extern int D_08AF14F4;
struct S { char p0[0xB8]; int fB8; int fBC; int fC0; char p1[0xE4 - 0xC4]; int fE4; int fE8; int fEC; int fF0; char p2[0x108 - 0xF4]; long long f108; };
void func_0897ABA4(struct S* s, int unused, int kind, int a3, long long pos, int n){
 long long rel; int code;
 if (D_08AF14F0 == 0) return;
 rel = 0;
 switch (kind){
 case 0: code = 0; break;
 case 1: code = 4; break;
 case 2: code = 5; break;
 case 3: rel = pos - s->f108; code = 6; break;
 case 4: rel = pos - s->f108; code = 7; break;
 case 5: code = 8; break;
 case 6: code = 9; break;
 default: code = 0; break; }
 D_08AF14F0(D_08AF14F4, s->fC0, code, s->fF0, s->fEC, rel, n, a3, pos, s->fE4, s->fB8); }
