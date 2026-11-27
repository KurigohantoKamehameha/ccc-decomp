/* 0x089A3514 — matches SNC 1.2.7503.0 -O2 -Xc=cp. Copied from an opcode-identical matched twin (tools/twins.py). */
struct S { char pad[0x8]; int v; };
extern "C" int func_089A3514(S* s){ return s->v; }

