typedef struct Vtx { char b[0x18]; } Vtx;
void *Model_GetVertexFormat(void *ctx, int a, int b);
int ModelClip_ClipTriangle(void *ctx, void *a, int b, Vtx *v);
void sceGuDrawArray(int prim, void *vtype, int count, void *idx, void *verts);
int ModelClip_DrawStrip(void *ctx, void *a, int b, int c, Vtx *v, unsigned int n)
{
    void *vt = Model_GetVertexFormat(ctx, 0, c);
    unsigned int i;
    for (i = 0; i + 2 < n; i++, v++) {
        if (ModelClip_ClipTriangle(ctx, a, b, v) != 0)
            sceGuDrawArray(4, vt, 3, 0, v);
    }
    return 0;
}
