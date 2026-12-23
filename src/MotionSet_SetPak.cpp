struct O { int a, b; int* f8; };
extern "C" void MotionSet_SetPak(O* o, int i, int v){ o->f8[i] = v; }
