/* 0x08820DD4 — matches SNC 1.2.7503.0 -O2 -Xc=cp. */
struct Q { char b[5]; };
extern "C" struct Q D_08B64458[1];
extern "C" struct Q *func_08820DD4(int i){ if (i >= 0 && (unsigned)i < 256) return &D_08B64458[i]; return 0; }
