struct R8 {
    int w[8];
};

extern "C" R8 *AnimArcHeader_Ctor(R8 *);
extern "C" int AnimArc_ReadHeader(void *, R8 *);
extern "C" int AnimArc_ReadEntry(void *, R8 *, void *, int);

extern "C" int AnimArc_GetEntry(void *a, void *out, int idx)
{
    R8 r;
    AnimArcHeader_Ctor(&r);
    if (!AnimArc_ReadHeader(a, &r))
        return 0;
    return AnimArc_ReadEntry(a, &r, out, idx);
}
