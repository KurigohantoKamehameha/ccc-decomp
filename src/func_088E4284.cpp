/* 0x088E4284 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Directory part of a path: copies it and cuts at the last / or backslash. */
extern "C" unsigned int strlen(const char*);
extern "C" char* strcpy(char*, const char*);
extern "C" char* func_088E4284(const char* p, char* d){ int n = strlen(p); int i; strcpy(d, p); for (i = n - 1; i >= 0; i--) { char c = *(const char*)((int)p + i); if (c == 0x5C || c == 0x2F) { d[i] = 0; break; } } return d; }
