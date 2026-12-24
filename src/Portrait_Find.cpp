struct R {
    int key;
    int a;
    int b;
};
extern "C" struct R g_PortraitTable[1];

extern "C" struct R *Portrait_Find(int k)
{
    struct R *p = g_PortraitTable;
    for (unsigned i = 0; i < 4; i++, p++)
        if (k == p->key)
            return p;
    return 0;
}
