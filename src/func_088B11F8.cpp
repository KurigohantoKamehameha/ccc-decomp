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
struct Panel {
    Part top[2];
    Sprite back;
    Part mid[2];
    Part low[2];
    Gauge left;
    Gauge right;
};
extern "C" void func_088B9680(Sprite *);
extern "C" void func_08878EB0(Gauge *);

extern "C" void func_088B11F8(Panel *p)
{
    for (int i = 0; i < 2; i++) p->top[i].draw();
    func_088B9680(&p->back);
    for (int i = 0; i < 2; i++) p->mid[i].draw();
    for (int i = 0; i < 2; i++) p->low[i].draw();
    func_08878EB0(&p->left);
    func_08878EB0(&p->right);
}
