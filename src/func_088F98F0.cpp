extern "C" unsigned int* func_088F98F0(unsigned int* p, int a, int b, int c, unsigned int d){ *p++ = (a << 24) | (((d >> 24) & 0xF) << 16) | c; *p++ = (b << 24) | (d & 0xFFFFFF); return p; }
