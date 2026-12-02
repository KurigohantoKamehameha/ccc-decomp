int func_08972014(const char* s){ int n = 0; int i; if (s[0] != '*') return -1; for (i = 1; i < 10; i++) { n *= 10; n += s[i] - '0'; } return n; }
