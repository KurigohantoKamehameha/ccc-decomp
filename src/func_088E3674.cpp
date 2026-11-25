/* 0x088E3674 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Selects command buffer 0 or 1 (current pointer and end). */
extern "C" char* D_08A29768; extern "C" char* D_08A2976C; extern "C" char** D_08B64DE0; extern "C" char D_08ABF17F[], D_08ADF17F[]; extern "C" char* D_08B672D4;
extern "C" void func_088E3674(int which){ if (which == 0) { D_08B64DE0 = &D_08A29768; D_08B672D4 = D_08ABF17F; } else if (which == 1) { D_08B64DE0 = &D_08A2976C; D_08B672D4 = D_08ADF17F; } }
