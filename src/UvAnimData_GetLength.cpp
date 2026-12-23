struct K { float f0; float f4; };
struct C { char pad[0x18]; void* vt; K* f1C; };
extern "C" float UvAnimData_GetLength(C* c){ K* k = c->f1C; if (!k) return 0.0f; return (k->f0 - 1.0f) * k->f4; }
