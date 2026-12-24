extern "C" {
extern void Trail_AddPoint(void *, float, float, int);
extern void Trail_DrawStrip(void *, unsigned char, unsigned char, void *);

void Trail_Draw(void *o, float x, float y, unsigned char a, int b, unsigned char c, void *d)
{
    Trail_AddPoint(o, x, y, b);
    Trail_DrawStrip(o, c, a, d);
}
}
