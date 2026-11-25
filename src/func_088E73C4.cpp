/* 0x088E73C4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Bump allocator for the 2D command buffer (4-byte aligned, null when full). */
extern "C" int D_08A2977C;
extern "C" int D_08A29780;
extern "C" char* D_08A29770;
extern "C" void* func_088E73C4(int size){ char* p; size = (size + 3) & ~3; if (D_08A2977C + size >= D_08A29780) return 0; p = D_08A29770 + D_08A2977C; D_08A2977C += size; return p; }
