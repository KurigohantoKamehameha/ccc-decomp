/* 0x088E1C10 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * strrchr (starts at the terminator). */
extern "C" int strlen(const char*);
extern "C" char* func_088E1C10(const char* s, char c){ int len, i; const char* p; if (!s) return 0; len = strlen(s); p = s + len; for (i = 0; i < len; i++) { if (*p == c) return (char*)p; p--; } return 0; }
