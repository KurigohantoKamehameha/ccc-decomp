extern "C" int D_08AAF180[], D_08ABF180[]; extern "C" int* D_08A29768; extern "C" int* D_08A2976C; extern "C" void RenderQueue_Run(int*);
extern "C" void Gfx_FlushDisplayLists(void){ int* a = D_08AAF180; int* b; RenderQueue_Run(a); b = D_08ABF180; RenderQueue_Run(b); D_08A29768 = a; a[0] = 0; D_08A2976C = b; b[0] = 0; }
