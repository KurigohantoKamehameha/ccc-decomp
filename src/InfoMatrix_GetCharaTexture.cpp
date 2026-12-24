extern "C" {

extern void InfoMatrix_GetCharaTexture(void *t, int i, int *out)
{
    int new_var;
    int v = -1;
    if ((i >= 0) && (i <= (new_var = 7))) {
        new_var = i;
        v = (new_var + 0x13E) << 16;
    }
    *out = v;
}
}
