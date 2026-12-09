void func_08911308(int, int, int, int);
void func_089124B0(int a, int ch, int vol){ int v = vol; if (ch) { int neg = v < 0; int r = 0; if (!neg) { if (0x7F < v) { v = 0x7F; } r = v; } func_08911308(ch, r, r, neg); } }
