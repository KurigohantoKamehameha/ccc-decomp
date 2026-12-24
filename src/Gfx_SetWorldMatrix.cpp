extern "C" {
void sceGuSetMatrix(int, const float *);

void Gfx_SetWorldMatrix(const float *m)
{
    sceGuSetMatrix(2, m);
}
}
