struct Rect {
    float x, y, z;
    int w;
};
struct Res {
    int f0;
    void *group;
};
struct Layout {
    Res *res;
};
extern "C" int D_08A29360;
extern "C" Rect *func_088B8A24(Layout *, int);
extern "C" void func_088E4DD8(void *, int, const Rect *);
extern "C" int func_088B74E4(Layout *, int, int);

extern "C" int func_088B7278(Layout *layout, int id, Rect *rect)
{
    Rect *r = func_088B8A24(layout, id);
    if (!r) return 0;
    *r = *rect;
    func_088E4DD8(layout->res->group, id, rect);
    func_088B74E4(layout, id, D_08A29360);
    return 1;
}
