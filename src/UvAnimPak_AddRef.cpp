struct O { int a, b, c; int fC; };
extern "C" O* UvAnimPak_AddRef(O* o){ if (o) o->fC++; return o; }
