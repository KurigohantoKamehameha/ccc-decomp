/* 0x08815E68 — matches SNC 1.2.7503.0 -O2 CPP. */
struct R { int x; int y; int z; int key; };
extern "C" R D_089AC860[1];
extern "C" int func_08815E68(int k, int *x, int *y){ for (unsigned i = 0; i < 7; i++) { if (k == D_089AC860[i].key) { *x = D_089AC860[i].x; *y = D_089AC860[i].y; return 1; } } return 0; }
