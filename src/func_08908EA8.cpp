struct H { unsigned short h0, h2; int a, b; void* fC; };
extern "C" int func_08908C34(H*);
extern "C" void* memcpy(void*, const void*, unsigned int);
extern "C" int func_08908EA8(H* h, void* dst){ if (!dst) return 0; if (func_08908C34(h) != 3) return 0; memcpy(dst, h->fC, 0x400); return 1; }
