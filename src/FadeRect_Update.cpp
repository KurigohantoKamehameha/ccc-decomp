typedef union { unsigned int word; unsigned char rgba[4]; } Color;

struct Rect {
    float left, top, right, bottom;
    Color color;
    Color base;
    int frame;
    int duration;
    unsigned int flags;
};

extern "C" void FadeRect_Update(Rect *r)
{
    unsigned int flags = r->flags;
    if (flags & 1) {
        int d = r->duration;
        float t = 1.0f;
        Color *dst = &r->color;
        Color *src = &r->base;
        if (d >= 0) {
            float fd = (float)d;
            if (++r->frame > d) r->frame = d;
            t = (float)r->frame / fd;
        }
        *dst = *src;
        r->color.rgba[3] = (unsigned char)(int)((float)r->color.rgba[3] * t);
    } else if (flags & 2) {
        int d = r->duration;
        float t = 0.0f;
        Color *dst = &r->color;
        Color *src = &r->base;
        if (d >= 0) {
            float fd = (float)d;
            if (--r->frame < 0) {
                r->frame = 0;
                r->flags = flags & ~2;
            }
            t = (float)r->frame / fd;
        }
        *dst = *src;
        r->color.rgba[3] = (unsigned char)(int)((float)r->color.rgba[3] * t);
    }
}
