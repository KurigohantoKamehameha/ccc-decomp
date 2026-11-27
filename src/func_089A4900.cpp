/* 0x089A4900 — matches SNC 1.2.7503.0 -O2 -Xc=cp. Copied from an opcode-identical matched twin (tools/twins.py). */
struct S { char pad[0x10]; int v; };
extern "C" void func_089A4900(S* s, int x){ s->v = x; }

