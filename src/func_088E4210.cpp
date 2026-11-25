/* 0x088E4210 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Copies a file name up to its first dot (strips the extension). */
extern "C" unsigned int strlen(const char*);
extern "C" char* func_088E4210(const char* s, char* d){ int n = strlen(s); int i; for (i = 0; i < n; i++) { char c = *(const char*)((int)s + i); if (c == 0x2E) break; d[i] = c; } d[i] = 0; return d; }
