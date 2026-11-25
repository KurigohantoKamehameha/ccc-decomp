/* 0x088E32A4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Selects the context buffer D_08AAE900. */
extern "C" {
extern char D_08AAE900[]; extern void* D_08A29724; void func_08998B70(void*);
void func_088E32A4(void){ D_08A29724 = D_08AAE900; func_08998B70(D_08AAE900); }
}
