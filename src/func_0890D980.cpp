/* 0x0890D980 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * Initialises the file list head and its lock. */
struct F { int f0; int f4; int f8; int fC; int f10; int pad14[11]; unsigned int f40; int f44; int pad48[2]; void* f50; int f54; int f58; int f5C; int f60[2]; int f68; int f6C; };
extern "C" F D_08B6C3E0;
extern "C" char D_08A29A0C[];
extern "C" F* func_0890D93C(F*);
extern "C" void func_08987F38(void*);
extern "C" void func_0890D980(void){ func_0890D93C(&D_08B6C3E0); func_08987F38(D_08A29A0C); }
