/* 0x088E34E0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Creates the VRAM heap (0xE0000 bytes) named D_089BE0B0. */
extern "C" {
extern char* D_08A2975C; extern char D_08B67270[]; extern const char D_089BE0B0[]; void func_0890E758(char*, void*, const char*, int, int);
void func_088E34E0(void){ func_0890E758(D_08A2975C, D_08B67270, D_089BE0B0, 0xE0000, 0); }
}
