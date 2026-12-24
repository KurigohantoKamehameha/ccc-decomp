extern "C" int Random_Next();

extern "C" float Random_Sign(void)
{
    int r0 = Random_Next();
    if (!((r0 & 0x1) == 0)) {
        return 1.0f;
    }
    return -1.0f;
}
