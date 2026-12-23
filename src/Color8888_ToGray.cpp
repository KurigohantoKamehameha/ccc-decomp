struct Rgba { unsigned char r, g, b, a; };
extern "C" Rgba Color8888_ToGray(Rgba c)
{
    if (c.r == 0 && c.g == 0xFF && c.b == 0) {
        *(unsigned int *)&c = 0;
        return c;
    }
    c.b = c.g = c.r = (int)(c.r * 0.299f + c.g * 0.587f + c.b * 0.114f);
    return c;
}
