extern "C" void Layout_Init(void*, int, int, int);
extern "C" void* Layout_Ctor(void* p, int b, int c, int d){ Layout_Init(p, b, c, d); return p; }
