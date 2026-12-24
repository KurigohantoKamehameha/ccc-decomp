extern "C" int sceDisplayWaitVblankStart();

extern "C" int MovieSync_WaitVblank(void)
{
    int ret = 0x0;
    sceDisplayWaitVblankStart();
    return ret;
}
