int func_0887A0A0();
int func_0887A15C(int a, unsigned int b, int idx){ int ok; int r[2]; r[0] = 0; r[1] = 0; ok = func_0887A0A0(a, b, r, r + 1); if (ok == 0 || idx < 0 || r[1] <= idx) { return 0; } return r[0] + idx * 20; }
