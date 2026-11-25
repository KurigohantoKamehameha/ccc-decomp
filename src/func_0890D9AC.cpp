/* 0x0890D9AC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * File system init: 32-entry pool of 0x70-byte entries, list, and the async I/O handle (priority 2). */
extern "C" void* D_08B6C46C;
extern "C" char D_08B6C460[];
extern "C" int D_08B6C470;
extern "C" void* func_088E4048(int, int);
extern "C" void func_088E418C(void*);
extern "C" void func_0897AA14(int*);
extern "C" void func_0897C4D0(int, int);
extern "C" void func_0890D9AC(void){ D_08B6C46C = func_088E4048(0x70, 0x20); func_088E418C(D_08B6C460); func_0897AA14(&D_08B6C470); func_0897C4D0(D_08B6C470, 2); }
