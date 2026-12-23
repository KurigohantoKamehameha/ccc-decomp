typedef void (*Fn)(int, int, void*);
extern "C" Fn D_08A29A24;
extern "C" int Debug_CallPrintHook(int a, int b, void* c){ if (D_08A29A24) D_08A29A24(a, b, c); return 0; }
