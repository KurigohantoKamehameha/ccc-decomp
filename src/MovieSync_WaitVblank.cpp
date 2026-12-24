extern "C" int sceDisplayWaitVblankStart();

extern "C" int MovieSync_WaitVblank(void *arg0)
{
    int ret = 0x0;
    sceDisplayWaitVblankStart();
    return ret;
}
