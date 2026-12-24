struct R {
    int key;
    int a;
    int b;
};
extern "C" struct R g_PortraitExTable[1];

extern "C" struct R *Portrait_FindEx(int k)
{
    struct R *p = g_PortraitExTable;
    for (unsigned i = 0; i < 4; i++, p++)
        if (k == p->key)
            return p;
    return 0;
}
