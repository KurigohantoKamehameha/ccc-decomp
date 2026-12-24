extern "C" int EventRes_GetServantPakIndex(void *t, int x)
{
    return (x - 25) % 5;
}
