union Out { struct { unsigned char r, g, b, a; }; int v; };
struct Actor { char p[0x3F0]; int flags; char q[0x1DC]; int color; char r[0x158C]; int mode, from, to, cur, total; };
inline void Set(Actor *s, int v) { s->flags |= 0x80; s->color = v; }
extern "C" void func_0880E028(Actor *s)
{
    if (s->mode) {
        int cur = ++s->cur;
        int total = s->total;
        if (cur < total) {
            Out c;
            c.r = (unsigned)(s->from >> 0 & 0xFF) + (int)((s->to >> 0 & 0xFF) - (unsigned)(s->from >> 0 & 0xFF)) / (float)total * cur;
            c.g = (unsigned)(s->from >> 8 & 0xFF) + (int)((s->to >> 8 & 0xFF) - (unsigned)(s->from >> 8 & 0xFF)) / (float)total * cur;
            c.b = (unsigned)(s->from >> 16 & 0xFF) + (int)((s->to >> 16 & 0xFF) - (unsigned)(s->from >> 16 & 0xFF)) / (float)total * cur;
            c.a = (unsigned)(s->from >> 24 & 0xFF) + (int)((s->to >> 24 & 0xFF) - (unsigned)(s->from >> 24 & 0xFF)) / (float)total * cur;
            Set(s, c.v);
        } else {
            if (s->mode == 2)
                s->mode = 0;
            if (s->mode != 3) {
                s->color = 0xFF9B9B9B;
                s->flags |= 0x80;
            } else
                Set(s, s->to);
        }
    }
}
