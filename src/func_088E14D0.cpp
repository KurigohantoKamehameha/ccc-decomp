/* 0x088E14D0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Copies 128-byte entry idx (after a 32-byte header) if it is in range. */
struct P { int a, b; };
struct B80 { P e[16]; };
struct Blk { int pad[8]; B80 b[1]; };
struct R8 { int a; int n; int w[6]; };
extern "C" int func_088E14D0(Blk* b, R8* r, B80* out, int idx){ if (b && idx >= 0 && idx < r->n) { B80* blocks = b->b; *out = blocks[idx]; return 1; } return 0; }
