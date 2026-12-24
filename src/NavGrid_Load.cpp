struct Hp {
    int f0, f4, f8;
    unsigned char bC, bD;
    char p[2];
    int f10;
    int f14;
    void *vt;
    Hp();
    ~Hp();
};

struct H {
    unsigned int flags;
    int n;
    int a[4];
    char *cells;
    int *routes;
};

extern "C" H *File_Load(void *, int, void *, int, void *, int);

extern "C" void *NavGrid_Load(char *name)
{
    Hp hp;
    H *h = File_Load(name, 0, 0, -1, 0, 0);
    if (!h)
        return 0;
    if (!(h->flags & 1)) {
        int i;
        h->cells = h->cells ? h->cells + (int)&h->cells : 0;
        h->routes = h->routes ? (int *)((char *)h->routes + (int)&h->routes) : 0;
        for (i = 0; i < h->n; i++) {
            h->routes[i] = h->routes[i] ? h->routes[i] + (int)&h->routes[i] : 0;
        }
        h->flags |= 1;
    }
    return h;
}
