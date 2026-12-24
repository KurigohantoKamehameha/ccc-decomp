union Word { float value; int bits; };
extern float func_0898C114(float, float);

float scalbnf(float x, int n)
{
    int k, bits;
    { union Word word; word.value = x; bits = word.bits; }
    k = (bits & 0x7F800000) >> 23;
    if (k == 0) {
        if ((bits & 0x7FFFFFFF) == 0)
            return x;
        x *= 33554432.0f;
        { union Word word; word.value = x; bits = word.bits; }
        k = ((bits & 0x7F800000) >> 23) - 25;
        if (n < -50000)
            return x * 1.0e-30f;
    }
    if (k == 0xFF)
        return x + x;
    k = k + n;
    if (k > 0xFE)
        return 1.0e30f * func_0898C114(1.0e30f, x);
    if (k > 0) {
        { union Word word; word.bits = (bits & 0x807FFFFF) | (k << 23); x = word.value; }
        return x;
    }
    if (k <= -25) {
        if (n > 50000)
            return 1.0e30f * func_0898C114(1.0e30f, x);
        else
            return 1.0e-30f * func_0898C114(1.0e-30f, x);
    }
    k += 25;
    { union Word word; word.bits = (bits & 0x807FFFFF) | (k << 23); x = word.value; }
    return x * 2.98023224e-08f;
}
