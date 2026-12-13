namespace {

struct __attribute__((aligned(16))) Offset {
    float x;
    float y;
};

struct Group;
struct Surface {
    void *resource;
    Group *group;
};
struct Layout {
    Surface *surface;
};

}

extern "C" Offset *func_08998730(Offset *, const Offset *, float);
extern "C" void func_088E52EC(Group *, int, const Offset *);

static inline Offset ScaleOffset(const Offset &source, float factor)
{
    Offset offset;
    func_08998730(&offset, &source, factor);
    return offset;
}

extern "C" void func_088B8064(Layout *layout, int part, const Offset *position)
{
    if (layout->surface) {
        Group *group = layout->surface->group;
        Offset scaled = ScaleOffset(*position, 100.0f);
        func_088E52EC(group, part, &scaled);
    }
}
