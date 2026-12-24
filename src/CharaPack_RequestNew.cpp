struct Entry {
    int used;
    void *obj;
    char p8[0x70];
    int id;
    int kind;
    char p80[0x1C];
    int value;
    int state;
    char pA4[0xA];
    unsigned char ready;
    char pAF[0x11];
};

extern "C" Entry *g_CharaPackEntries;
extern "C" int CharaPack_RequestByName(Entry *, const char *, int);

extern "C" void CharaPack_RequestNew(const char *name, int a)
{
    for (int i = 0; i < 50; i++) {
        Entry *e = &g_CharaPackEntries[i];
        if (!e->used) {
            e->used = 1;
            CharaPack_RequestByName(e, name, a);
            do {
            } while (0);
            return;
        }
    }
}
