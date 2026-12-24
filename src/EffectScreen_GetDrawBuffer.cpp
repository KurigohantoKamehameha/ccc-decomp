extern "C" int g_FrameIndex;
extern "C" char *sceGeEdramGetAddr(void);

extern "C" char *EffectScreen_GetDrawBuffer(void)
{
    char *p = sceGeEdramGetAddr();
    if (!(g_FrameIndex & 1))
        p += 0x44000;
    return p;
}
