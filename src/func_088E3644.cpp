/* 0x088E3644 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Command: sceGuSetMatrix(type, matrix); 0x60-byte command. */
struct MtxCmd { int op; int pad[3]; float m[16]; int type; int pad2[3]; };
extern "C" void sceGuSetMatrix(int, const float*);
extern "C" MtxCmd* func_088E3644(MtxCmd* c){ sceGuSetMatrix(c->type, c->m); return c + 1; }
