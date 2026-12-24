struct CB {
    int a, b;
    void (*fn)(void);
};

extern "C" int GfxCmd_RunCallback(CB *c)
{
    c->fn();
    return 1;
}
