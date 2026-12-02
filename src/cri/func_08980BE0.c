int func_08980BE0(char c){ int t; if (c) { t = c; t = t - 'a'; } else { t = c; t = t - 'a'; } if ((unsigned char)t < 26) return (char)(c - 32); if (c == '\\') return '/'; return c; }
