struct W {
    int data;
    unsigned short created : 1;
    unsigned short f1 : 1;
    unsigned short rest : 14;
    unsigned short startFrame;
};

extern "C" void EffectTrack_Setup(struct W *s, int base, unsigned short *p)
{
    s->startFrame = p[0];
    int o = 0;
    if (p[1])
        o = base + p[1];
    s->data = o;
    s->f1 = p[2] & 1;
}
