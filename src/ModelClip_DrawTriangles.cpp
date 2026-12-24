extern "C" {
typedef struct Tri {
    char b[0x48];
} Tri;

void *Model_GetVertexFormat(void *ctx, int a, int b);
int ModelClip_ClipTriangle(void *ctx, void *a, int b, Tri *t);
void sceGuDrawArray(int prim, void *vtype, int count, void *idx, void *verts);

int ModelClip_DrawTriangles(void *ctx, void *a, int b, int c, Tri *t, unsigned int n)
{
    void *vt = Model_GetVertexFormat(ctx, 0, c);
    unsigned int i;
    for (i = 0; i < n; i += 3, t++) {
        if (ModelClip_ClipTriangle(ctx, a, b, t) != 0)
            sceGuDrawArray(4, vt, 3, 0, t);
    }
    return 0;
}
}
