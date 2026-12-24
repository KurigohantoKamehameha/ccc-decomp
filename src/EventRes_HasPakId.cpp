struct R {
    char pad[0x84];

    struct {
        int k;
        char p[0x84];
    } a[15], b[15];
};

extern "C" int EventRes_HasPakId(struct R *s, int v)
{
    for (int i = 0; i < 15; i++) {
        if (s->a[i].k == v)
            return 1;
        if (s->b[i].k == v)
            return 1;
    }
    return 0;
}
