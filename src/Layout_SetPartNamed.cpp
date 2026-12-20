extern "C" int Layout_FindPart(void*, int);
extern "C" int Layout_SetPart(void*, int, int);
extern "C" int Layout_SetPartNamed(void* a, int b, int c){ return Layout_SetPart(a, Layout_FindPart(a, b), c); }
