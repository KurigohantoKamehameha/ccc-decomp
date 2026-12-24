extern "C" void MinimapFlags_Clear(void *, int, int, int);

extern "C" void *MinimapFlags_Ctor(void *p, int b, int c, int d)
{
    MinimapFlags_Clear(p, b, c, d);
    return p;
}
