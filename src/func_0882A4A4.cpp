extern "C" int rand(void);
extern "C" void func_0895B274(void *);
struct Range { char pad[0x1C]; int low, high; int Pick() { int span = high - low; if (!span) span = low; return low + rand() % span; } };
struct State {
    char pad00[0x344];
    unsigned int flags;
    char pad348[0x6C];
    int choice;
    char pad3B8[0x594];
    Range *range;
    char pad950[0x1270];
    void *f1BC0;
    char pad1BC4[0x18];
    float f1BDC;
};
union RI { Range *r; int i; };
extern "C" void func_0882A4A4(State *s)
{
    s->choice = s->range->Pick();
    s->flags &= ~8u;
    if (s->f1BC0) {
        func_0895B274(s->f1BC0);
        s->f1BC0 = 0;
    }
    s->f1BDC = 1.0f;
}
