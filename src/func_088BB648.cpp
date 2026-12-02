/* 0x088BB648 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
extern "C" {
typedef unsigned char u8;
struct Slot { int a, n; };
struct S { char pad[0x8]; struct Slot slot[8]; };
extern struct S D_08B64380;
int func_0890E978(void *, int);
void func_088BBB48(int);
u8 func_088BB648(u8 flag){ u8 r = ((u8)(D_08B64380.slot[5].n == 0) || func_0890E978(&D_08B64380, 5) != 0) ? 1 : 0; if (r && flag) func_088BBB48(2); return r; }
}


