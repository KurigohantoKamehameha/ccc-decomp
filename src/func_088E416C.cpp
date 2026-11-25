/* 0x088E416C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Calls func_088E41B8 with a member at +8 and the enclosing object of a list node (-12). */
extern "C" void func_088E41B8(char*, char*);
extern "C" void func_088E416C(char* a, char* b){ char* c = b - 12; func_088E41B8(a + 8, c); }
