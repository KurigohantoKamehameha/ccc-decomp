struct R {
    int key;
    int a;
    int b;
};
extern "C" struct R g_PortraitEventTable[1];

extern "C" struct R *Portrait_FindEvent(int k)
{
    struct R *p = g_PortraitEventTable;
    for (unsigned i = 0; i < 13; i++, p++)
        if (k == p->key)
            return p;
    return 0;
}
