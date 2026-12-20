extern "C" int Layout_FindPart(void*, int);
extern "C" int Layout_SetPartAlpha(void*, int, int);
extern "C" int func_088B7B88(void* a, int b, int c){ return Layout_SetPartAlpha(a, Layout_FindPart(a, b), c); }
