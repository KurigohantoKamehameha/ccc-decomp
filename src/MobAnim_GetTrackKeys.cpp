struct P { int a; char* b; };
struct H { short flags; short pad; int n4; int f8; P* fC; };
extern "C" char* MobAnim_GetTrackKeys(H* h, int n){ int s = 0; int i; char* b; for (i = 0; i < n; i++) s += h->fC[i].a; b = (char*)(h->n4 * 8 + (int)h) + 0x10; if (h->flags & 2) return b + s * 0x34; return b + s * 0x28; }
