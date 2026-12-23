extern "C" int D_08AAF180[]; extern "C" int* D_08A29768; extern "C" void RenderQueue_Run(int*);
extern "C" void RenderQueue_Flush(void){ int* b = D_08AAF180; RenderQueue_Run(b); D_08A29768 = b; b[0] = 0; }
