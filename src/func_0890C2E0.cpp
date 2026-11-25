/* 0x0890C2E0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Size of an aligned block: (size + align + 0x58 header + align - 1) rounded down to align. */
extern "C" char* func_0890C2E0(char* a, int al){ return (char*)((int)(a + al + 0x58 + al - 1) & -al); }
