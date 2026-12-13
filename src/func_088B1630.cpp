struct Widget {
    char pad[0x44];
    virtual ~Widget();
    virtual void draw();
};
struct Part : Widget {
    int f48;
    int f4C;
};
struct Sprite {
    char pad[0x50];
};
struct Gauge {
    char pad[0x40];
};
struct Board {
    Part a[5];
    Part b[5];
    Part c[5];
    Part d[5];
    Part e[2];
    Sprite back;
    Gauge left;
    Gauge right;
};
extern "C" void func_088B9680(Sprite *);
extern "C" void func_08878EB0(Gauge *);

extern "C" void func_088B1630(Board *p)
{
    for (int i = 0; i < 5; i++) {
        p->a[i].draw();
        p->b[i].draw();
        p->c[i].draw();
        p->d[i].draw();
    }
    for (int i = 0; i < 2; i++) p->e[i].draw();
    func_088B9680(&p->back);
    func_08878EB0(&p->left);
    func_08878EB0(&p->right);
}
