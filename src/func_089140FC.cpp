/* 0x089140FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Dialog task update: polls the dialog and finishes when it closes. */
struct M { unsigned char b0, b1; char p[2]; };
struct W { char pad[0x44]; void* vt; M m48; char p2[0x314 - 0x4C]; unsigned char b314; };
extern "C" void func_08914DF0(M*);
extern "C" void func_089142A8(W*);
extern "C" void func_089140FC(W* w){ if (w->b314) { func_08914DF0(&w->m48); if (!w->m48.b0) func_089142A8(w); } }
