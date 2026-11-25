/* 0x088E34AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * VRAM heap start = EDRAM base + 0xEC000; then creates the VRAM heap. */
extern "C" {
extern char D_EC000[]; extern char* D_08A2975C; void func_088E34E0(void); unsigned int sceGeEdramGetAddr(void);
void func_088E34AC(void){ D_08A2975C = (char*)((unsigned int)D_EC000 + sceGeEdramGetAddr()); func_088E34E0(); }
}
