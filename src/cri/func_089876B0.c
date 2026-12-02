int func_089876A8(unsigned char*);
int func_089876B0(unsigned char* p, unsigned int n){ unsigned int o = func_089876A8(p); if (n < o + 2) return 0; return (p[o] << 8) | p[o + 1]; }
