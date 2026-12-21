struct __attribute__((aligned(16))) Position {
    float x, y, z;
    Position() {}
    Position(const Position &p) : x(p.x), y(p.y), z(p.z) {}
};

struct View {
    char pad00[0x330];
    Position center, point;
    char pad350[0x184];
    int frame, mode;
    unsigned char finished;
};

extern "C" int func_0882CBF4(View *, int, int, Position *, Position *);

extern "C" void func_0882EC90(View *view)
{
    Position temp, point, center;
    float xValue;
    temp.x = xValue = view->point.x;
    temp.y = view->point.y;
    temp.z = view->point.z;
    View *viewValue = view;
    point = temp;
    temp.x = viewValue->center.x;
    View *view2 = view;
    temp.y = view2->center.y;
    temp.z = view2->center.z;
    center = temp;
    view->finished = func_0882CBF4(view, view->mode, view->frame, &point, &center);
    view2->point = point;
    view2->center = center;
}
