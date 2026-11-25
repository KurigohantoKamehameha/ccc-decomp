/* 0x088FD574 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Runs func_088FD5D4 on the index from func_088FD758. */
extern "C" int func_088FD758(void*);
extern "C" int func_088FD5D4(void*, int);
extern "C" int func_088FD574(void* o){ return func_088FD5D4(o, func_088FD758(o)); }
