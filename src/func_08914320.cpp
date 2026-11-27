/* 0x08914320 — matches SNC 1.2.7503.0 -O2 -Xc=cp. Copied from an opcode-identical matched twin (tools/twins.py). */
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" char D_08A2D108[1];
extern "C" void func_08915154(M*, int);
extern "C" void func_0890F004(W*, int);
extern "C" void func_088E1B34(void*);
extern "C" void func_08914320(W* w, int flag){ if (w) { w->vt = D_08A2D108; func_08915154(&w->m48, 2); func_0890F004(w, 0); if (flag & 1) func_088E1B34(w); } }

