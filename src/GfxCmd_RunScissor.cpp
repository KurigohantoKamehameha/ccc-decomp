struct R { int a, b; int x0, y0, x1, y1; };
extern "C" void sceGuScissor(int, int, int, int);
extern "C" int GfxCmd_RunScissor(R* r){ sceGuScissor(r->x0, r->y0, r->x1 - r->x0, r->y1 - r->y0); return 1; }
