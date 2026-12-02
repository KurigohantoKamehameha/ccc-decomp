/* 0x08824B6C — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" unsigned char *D_08A2837C;
extern "C" short func_08824B6C(int i){ if (i < 0 || i >= 0x212) return -1; union { unsigned char b[2]; unsigned short s; } u; unsigned char *p = D_08A2837C + i * 48 + 0x1A; u.b[0] = p[0]; u.b[1] = p[1]; return (short)u.s; }

