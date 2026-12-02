/* 0x08824F80 — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" char *D_08A28380;
extern "C" char *func_08824F80(int i){ if (i < 0 || i >= 0x212) return 0; char **t = &D_08A28380; int n = i * 5 + 3; char *p = *t; for (; n != 0; n--) while (*p++); return p; }

