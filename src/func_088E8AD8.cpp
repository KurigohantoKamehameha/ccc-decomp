struct CB { int a, b; void (*fn)(void); };
extern "C" int func_088E8AD8(CB* c){ c->fn(); return 1; }
