/* 0x08959E78 — matches SNC 1.2.7503.0 -O2 -Xc=cp. Copied from an opcode-identical matched twin (tools/twins.py). */
struct Obj { char pad[0x34]; unsigned char f34; char pad2[0x44 - 0x35]; void* vtbl; char pad3[0x50 - 0x48]; char sub[1]; };
extern "C" char D_08A2D370[1];
extern "C" void func_08873DCC(void*, int);
extern "C" void func_0890F004(Obj*, int);
extern "C" void func_088E1B34(void*);
extern "C" void func_08959E78(Obj* o, int flag){ if (o) { o->vtbl = D_08A2D370; o->f34 = 1; func_08873DCC(o->sub, 2); func_0890F004(o, 0); if (flag & 1) func_088E1B34(o); } }

