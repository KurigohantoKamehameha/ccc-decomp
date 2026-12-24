extern "C" {
extern char g_MatrixStack[];
extern void *g_MatrixStackTop;
void Vfpu_Mat4Identity(void *);

void Gfx_InitMatrixStack(void)
{
    g_MatrixStackTop = g_MatrixStack;
    Vfpu_Mat4Identity(g_MatrixStack);
}
}
