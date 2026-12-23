typedef struct Obj {
    char pad0[0x188];
    int from;
    int to;
    int cur;
    int total;
} Obj;

void BgField_SetModelsColor(Obj *, int);

void BgField_UpdateColorFade(Obj *o) {
    if (o->total) {
        if (o->cur != o->total) {
            unsigned r = (int)((float)(unsigned)(o->from & 0xFF) + (float)(int)((o->to & 0xFF) - (o->from & 0xFF)) / (float)o->total * (float)o->cur) & 0xFF;
            unsigned g = (int)((float)(unsigned)((o->from >> 8) & 0xFF) + (float)(int)(((o->to >> 8) & 0xFF) - ((o->from >> 8) & 0xFF)) / (float)o->total * (float)o->cur) & 0xFF;
            unsigned b = (int)((float)(unsigned)((o->from >> 16) & 0xFF) + (float)(int)(((o->to >> 16) & 0xFF) - ((o->from >> 16) & 0xFF)) / (float)o->total * (float)o->cur) & 0xFF;
            unsigned a = (int)((float)(unsigned)((o->from >> 24) & 0xFF) + (float)(int)(((o->to >> 24) & 0xFF) - ((o->from >> 24) & 0xFF)) / (float)o->total * (float)o->cur) & 0xFF;
            unsigned col = (g << 8) | r;
            col |= a << 24;
            col |= b << 16;
            BgField_SetModelsColor(o, col);
        }
        o->cur = o->cur + 1;
        {
            int neg = o->total < 0;
            o->cur = neg ? 0 : (o->cur < o->total ? o->cur : o->total);
        }
    }
}
