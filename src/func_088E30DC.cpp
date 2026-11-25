/* 0x088E30DC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Enables or disables GU state 0xB + light index (lighting / light 0-3). */
extern "C" void sceGuEnable(int);
extern "C" void func_0899699C(int);
extern "C" void func_088E30DC(unsigned char n, unsigned char on){ int s = 0xB; if (n == 1) s = 0xC; else if (n == 2) s = 0xD; else if (n == 3) s = 0xE; if (on) sceGuEnable(s); else func_0899699C(s); }
