extern "C" int D_08A2973C, D_08A29740, D_08A29744;
extern "C" void sceGuClearColor(int);
extern "C" void sceGuClearDepth(int);
extern "C" void sceGuClearStencil(int);

extern "C" void Gfx_SetClearValues(int a, int b, int c)
{
    sceGuClearColor(a);
    D_08A2973C = a;
    sceGuClearDepth(b);
    D_08A29740 = b;
    sceGuClearStencil(c);
    D_08A29744 = c;
}
