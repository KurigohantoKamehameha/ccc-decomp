extern "C" {
void sceGuTexMapMode(int, int, int);

int *RenderQueue_RunTexMapMode(int *p)
{
    sceGuTexMapMode(p[1], p[2], p[3]);
    return p + 4;
}
}
