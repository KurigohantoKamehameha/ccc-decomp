/* 0x08912538 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Stops everything and resets the BGM request to defaults (volume 0x7F, pan 0x40). */
struct Snd { char pad[0x19C61]; unsigned char b61; char p62[6]; int f68; int f6C; unsigned char b70; char p71[3]; int f74; int f78; int f7C; };
extern "C" void func_08911478(void);
extern "C" void func_08912538(Snd* s){ func_08911478(); s->f68 = -1; s->f6C = -1; s->b70 = 0; s->f74 = 0; s->f78 = 0x7F; s->f7C = 0x40; }
