/* 0x088E1BEC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * File extension: the text after the last "." (func_088E1C10 = strrchr), or NULL. */
extern "C" char* func_088E1C10(const char*, int);
extern "C" char* func_088E1BEC(const char* s){ char* p = func_088E1C10(s, '.'); if (p) p++; return p; }
