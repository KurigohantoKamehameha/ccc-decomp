extern "C" { int sceGuColorMaterial(int); void sceGuDepthMask(int); void sceGuTexFilter(int, int); void sceGuFog(float, float, int); void func_08997014(int, int, int, int); void sceGuTexFunc(int, int); void sceGuTexOffset(float, float); void func_08997050(int); void sceGuTexWrap(int, int); void sceGuDisable(int, int); void sceGuBoneMatrix(int, void *); void sceGuClutLoad(int, void *); void sceGuClutMode(int, int, int, int); void func_08996C74(int, int, int, int); void func_08996C90(int, int, int, int, int, int, int); void sceGuBlendFunc(int, int, int, int, int); void sceGuColorFunc(int, int, int); void sceGuAlphaFunc(int, int, int); void sceGuStencilFunc(int, int, int); void sceGuDepthFunc(int); void Gfx_PushMatrix(void *); void Gfx_PopMatrix(void); void Gfx_SetWorldMatrix(void *); void sceGuDrawArray(int, int, int, int, int); int *RenderQueue_RunTexMapMode(int *); int *RenderQueue_RunTexProjMapMode(int *); int *RenderQueue_RunMatrix(int *); void func_0899728C(int, int, int, int, int); void func_08997110(int, int, int, int); void func_08996F7C(int, int); void sceGuAmbient(int); void func_08996744(int); void sceGuCallList(int); }
struct Fn { int op; unsigned char kind; int a, b, c; };
extern "C" void RenderQueue_Run(int *p)
{
    while (*p) {
        switch (*p) {
        case 21: func_08996F7C(p[1], p[2]); p += 3; break;
        case 22: func_08997110(p[1], p[2], p[3], p[4]); p += 5; break;
        case 23: func_0899728C(p[1], p[2], p[3], p[4], p[5]); p += 6; break;
        case 24: p = RenderQueue_RunTexMapMode(p); break;
        case 25: p = RenderQueue_RunTexProjMapMode(p); break;
        case 26: p = RenderQueue_RunMatrix(p); break;
        case 29: sceGuDrawArray(p[1], p[2], p[3], p[4], p[5]); p += 6; break;
        case 20: Gfx_SetWorldMatrix(p + 4); p += 20; break;
        case 19: Gfx_PopMatrix(); p += 1; break;
        case 18: Gfx_PushMatrix(p + 4); p += 20; break;
        case 17: {
            Fn *f = (Fn *)p;
            switch (f->kind) {
            case 0: sceGuColorFunc(f->a, f->b, f->c); break;
            case 1: sceGuAlphaFunc(f->a, f->b, f->c); break;
            case 2: sceGuStencilFunc(f->a, f->b, f->c); break;
            case 3: sceGuDepthFunc(f->a); break;
            }
            p += 5;
            break;
        }
        case 16: sceGuBlendFunc(p[1], p[2], p[3], p[4], p[5]); p += 6; break;
        case 15: func_08996C90(p[1], p[2], p[3], p[4], p[5], p[6], p[7]); p += 8; break;
        case 14: func_08996C74(p[1], p[2], p[3], p[4]); p += 5; break;
        case 13: sceGuClutMode(p[1], p[2], p[3], p[4]); p += 5; break;
        case 12: sceGuClutLoad(p[1], (void *)p[2]); p += 3; break;
        case 11: sceGuBoneMatrix(p[1], p + 4); p += 20; break;
        case 10: sceGuDisable(p[1], ((unsigned char *)p)[8]); p += 3; break;
        case 9: sceGuTexWrap(((unsigned char *)p)[4], ((unsigned char *)p)[5]); p += 2; break;
        case 8: func_08997050(((unsigned char *)p)[4]); p += 2; break;
        case 7: sceGuTexOffset(((float *)p)[1], ((float *)p)[2]); p += 3; break;
        case 6: sceGuTexFunc(p[1], p[2]); p += 3; break;
        case 5: func_08997014(0, p[2], p[1], p[3]); p += 4; break;
        case 4: sceGuFog(((float *)p)[2], ((float *)p)[3], p[1]); p += 4; break;
        case 3: sceGuTexFilter(p[1], p[2]); p += 3; break;
        case 2: sceGuDepthMask(p[1]); p += 2; break;
        case 1: sceGuColorMaterial(p[1]); p += 2; break;
        case 27: ((void (*)(int))p[1])(p[2]); p += 3; break;
        case 28: sceGuAmbient(p[1]); p += 2; break;
        case 30: func_08996744(0); sceGuCallList(p[1]); p += 2; break;
        case 31: ((void (*)(int, void *, float))p[1])(p[2], p + 4, ((float *)p)[8]); p += 12; break;
        }
    }
}