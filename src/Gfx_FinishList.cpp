extern "C" {
void sceGuFinish(void);
void sceGuSync(int, int);

void Gfx_FinishList(void)
{
    sceGuFinish();
    sceGuSync(0, 0);
}
}
