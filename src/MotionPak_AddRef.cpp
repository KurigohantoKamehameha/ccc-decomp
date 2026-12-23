struct O { int a, b, c; int fC; };
extern "C" O* MotionPak_AddRef(O* o){ if (o) o->fC++; return o; }
