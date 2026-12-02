extern "C" int Layout_FindPart(void*, int, int, int);
extern "C" int func_088B796C(void*, int);
extern "C" int func_088B79C0(void* a, int b, int c, int d){ return func_088B796C(a, Layout_FindPart(a, b, c, d)); }
