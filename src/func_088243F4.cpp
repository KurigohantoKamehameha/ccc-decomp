/* 0x088243F4 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" unsigned char *D_08A28370;
extern "C" short func_088243F4(int i){ if (i < 0 || i >= 0x346) return -1; union { unsigned char b[2]; unsigned short s; } u; unsigned char *p = D_08A28370 + i * 14 + 0x6; u.b[0] = p[0]; u.b[1] = p[1]; return (short)u.s; }

