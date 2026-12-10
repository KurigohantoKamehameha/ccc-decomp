typedef struct Tri { char b[0x48]; } Tri;
void *func_088FDE48(void *ctx, int a, int b);
int func_08907024(void *ctx, void *a, int b, Tri *t);
void sceGuDrawArray(int prim, void *vtype, int count, void *idx, void *verts);
int func_08906788(void *ctx, void *a, int b, int c, Tri *t, unsigned int n)
{
    void *vt = func_088FDE48(ctx, 0, c);
    unsigned int i;
    for (i = 0; i < n; i += 3, t++) {
        if (func_08907024(ctx, a, b, t) != 0)
            sceGuDrawArray(4, vt, 3, 0, t);
    }
    return 0;
}
