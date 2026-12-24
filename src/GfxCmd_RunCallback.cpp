struct CB {
    int a, b;
    void (*fn)(void);
};

extern "C" int GfxCmd_RunCallback(void *cArg)
{
    CB *c = (CB *)cArg;
    c->fn();
    return 1;
}
