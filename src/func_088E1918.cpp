/* 0x088E1918 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Heap by index 0-6 (heap 3 is the main heap used by new/delete). */
extern "C" char D_08A2E6F8[], D_08A2E75C[], D_08A2E630[], D_08A2E694[], D_08A2E7C0[], D_08A2E824[], D_08A2E888[];
extern "C" void* func_088E1918(int i){ void* h = 0; if (i == 0) h = D_08A2E6F8; if (i == 1) h = D_08A2E75C; if (i == 2) h = D_08A2E630; if (i == 3) h = D_08A2E694; if (i == 4) h = D_08A2E7C0; if (i == 5) h = D_08A2E824; if (i == 6) h = D_08A2E888; return h; }
