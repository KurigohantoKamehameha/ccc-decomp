/* 0x088F35FC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Camera: upload the projection matrix. */
extern "C" float* func_088F2B70(void*);
extern "C" void func_088E3224(float*);
extern "C" void func_088F35FC(void* c){ func_088E3224(func_088F2B70(c)); }
