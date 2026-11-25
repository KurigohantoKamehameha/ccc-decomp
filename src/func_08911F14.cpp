/* 0x08911F14 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Stores the current BGM request (ids, flag, volume, pan, fade). */
struct Snd { char pad[0x19C61]; unsigned char b61; char p62[6]; int f68; int f6C; unsigned char b70; char p71[3]; int f74; int f78; int f7C; };
extern "C" void func_08911F14(Snd* s, int a, int b, unsigned char c, int d, int e, int f){ s->f6C = a; s->f68 = b; s->b70 = c; s->f74 = d; s->f78 = e; s->f7C = f; }
