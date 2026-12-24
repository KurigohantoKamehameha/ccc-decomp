extern "C" {
int NameEntryRes_Release(void *);
void Mem_Free(void *);
}

template <class T> struct R {
    T p;

    R(T q) : p(q) {}
};

struct H {
    int flags;
    void *self;

    H(void *s, int f)
    {
        self = s;
        flags = f;
    }
};

extern "C" void NameEntryRes_Dtor(void *self, int flags)
{
    int g = flags;
    void *q = self;
    if (q) {
        H h(q, g);
        NameEntryRes_Release(q);
        q = h.self;
        g = h.flags;
        if (g & 1)
            Mem_Free(q);
    }
}
