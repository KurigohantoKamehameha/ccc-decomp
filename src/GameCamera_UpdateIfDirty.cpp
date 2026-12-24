struct B {
    char pad[0x44];
    virtual ~B();
    virtual void f1();
};

struct C : B {
    unsigned flags;
};

extern "C" int GameCamera_UpdateIfDirty(C *c)
{
    if (c->flags & 0x20) {
        c->f1();
        c->flags &= ~0x20;
        return 1;
    }
    return 0;
}
