extern "C" {
extern char D_08AAE900[]; extern void* D_08A29724; void Vfpu_Mat4Identity(void*);
void Gfx_InitMatrixStack(void){ D_08A29724 = D_08AAE900; Vfpu_Mat4Identity(D_08AAE900); }
}
