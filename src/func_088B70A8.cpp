extern "C" int Layout_FindPart(void*, int, int, int);
extern "C" int func_088B705C(void*, int);
extern "C" int func_088B70A8(void* a, int b, int c, int d){ return func_088B705C(a, Layout_FindPart(a, b, c, d)); }
