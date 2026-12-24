extern "C" {
extern char g_GuDisplayList[];
void sceGuStart(int, void *, int);

void Gfx_StartList(void)
{
    sceGuStart(0, g_GuDisplayList, 0x80000);
}
}
