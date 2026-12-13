struct Equip {
    int w[0x2E];
};
struct Slot {
    Equip equip;
    int value;
};
extern "C" int Equip_CountOwned(void);
extern "C" Equip *func_08804C34(int, int);
extern "C" int func_088BC09C(void);

extern "C" int func_088BBF60(Slot *out, int max, int skip)
{
    if (!out || max <= 0) return 0;
    int n = 0;
    int count = Equip_CountOwned();
    for (int i = 0; i < count; i++) {
        Equip *e = func_08804C34(i, 0);
        if (!e) continue;
        if (--skip >= 0) continue;
        out[n].equip = *e;
        out[n].value = func_088BC09C();
        if (++n >= max) break;
    }
    return n;
}
