/* 0x088E430C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * File name part of a path: copies what follows the last / or backslash. */
extern "C" unsigned int strlen(const char*);
extern "C" char* strcpy(char*, const char*);
extern "C" char* func_088E430C(const char* p, char* d){ int found = 0; int n = strlen(p); int i; for (i = n - 1; i > 0; i--) { char c = *(const char*)((int)p + i); if (c == 0x5C || c == 0x2F) { found = 1; break; } } if (found) i++; strcpy(d, (const char*)((int)p + i)); return d; }
