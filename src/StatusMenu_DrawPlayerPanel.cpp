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
extern "C" void Surface_Draw(Sprite *);
extern "C" void Gauge_Draw(Gauge *);

extern "C" void StatusMenu_DrawPlayerPanel(Panel *p)
{
    for (int i = 0; i < 2; i++) p->top[i].draw();
    Surface_Draw(&p->back);
    for (int i = 0; i < 2; i++) p->mid[i].draw();
    for (int i = 0; i < 2; i++) p->low[i].draw();
    Gauge_Draw(&p->left);
    Gauge_Draw(&p->right);
}
