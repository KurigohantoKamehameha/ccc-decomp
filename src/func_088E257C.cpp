/* 0x088E257C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Sets the three off-screen render targets (VRAM 0x88000, 0xAA000, 0xCD000); returns this. */
extern "C" char D_88000[]; extern "C" char D_AA000[]; extern "C" char D_CD000[];
struct Bufs { int a, b; void* p8; void* pC; void* p10; };
extern "C" Bufs* func_088E257C(Bufs* b){ b->p8 = D_88000; b->pC = D_AA000; b->p10 = D_CD000; return b; }
