/* 0x088E116C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Creates the 0xA0-byte singleton (constructor func_088E104C) into D_08A296E8. */
extern "C" void* func_088E1994(unsigned int);
extern "C" void* func_088E104C(void*);
extern "C" void* D_08A296E8;
extern "C" void func_088E116C(void){ void* r = 0; void* p = func_088E1994(0xA0); if (p) { func_088E104C(p); r = p; } D_08A296E8 = r; }
