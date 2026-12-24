extern "C" {
void sceGuTexProjMapMode(int);

int *RenderQueue_RunTexProjMapMode(int *p)
{
    sceGuTexProjMapMode(p[1]);
    return p + 2;
}
}
