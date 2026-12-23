extern "C" {
struct Item {
    char pad00[0x40];
    int a;
    int b;
    int c;
    int d;
};

struct Hdr {
    int f00;
    int count;
    int f08;
    int data;
    int flags;
};

struct Obj {
    Hdr *hdr;
};

void Motion_Relocate(Obj *o) {
    int i;
    Item *it;
    Hdr *h = o->hdr;
    if (!(h->flags & 8)) {
        {
            int v = h->data;
            int r = 0;
            if (v) r = v + (int)&h->data;
            h->data = r;
        }
        h = o->hdr;
        it = (Item *)h->data;
        for (i = 0; i < h->count; i++, h = o->hdr) {
            {
                int r = 0;
                int v = it[i].a;
                if (v) r = v + (int)&it[i].a;
                it[i].a = r;
            }
            {
                int r = 0;
                int v = it[i].b;
                if (v) r = v + (int)&it[i].b;
                it[i].b = r;
            }
            {
                int r = 0;
                int v = it[i].c;
                if (v) r = v + (int)&it[i].c;
                it[i].c = r;
            }
            if (o->hdr->flags & 4) {
                {
                    int r = 0;
                    int v = it[i].d;
                    if (v) r = v + (int)&it[i].d;
                    it[i].d = r;
                }
            }
        }
        h->flags |= 8;
    }
}
}
