extern "C" int Layout_FindPart(void*, int, int, int);
extern "C" int Layout_GetPartColor(void*, int);
extern "C" int Layout_GetPartColorNamed(void* a, int b, int c, int d){ return Layout_GetPartColor(a, Layout_FindPart(a, b, c, d)); }
