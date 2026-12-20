extern "C" int Layout_FindPart(void*, int);
extern "C" int Layout_SetPartColor(void*, int, int);
extern "C" int func_088B7A2C(void* a, int b, int c){ return Layout_SetPartColor(a, Layout_FindPart(a, b), c); }
