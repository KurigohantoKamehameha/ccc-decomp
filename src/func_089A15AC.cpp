/* 0x089A15AC — matches SNC 1.2.7503.0 -O2 -Xc=cp. Copied from an opcode-identical matched twin (tools/twins.py). */
struct S { char pad[0x10]; int v; };
extern "C" void func_089A15AC(S* s, int x){ s->v = x; }

