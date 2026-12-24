extern "C" {
void sceGuSetMatrix(int, const float *);

void Gfx_SetWorldMatrix(const void *m)
{
    sceGuSetMatrix(2, (const float *)m);
}
}
