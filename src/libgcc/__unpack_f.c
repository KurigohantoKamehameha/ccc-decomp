struct Bits { unsigned fraction : 23; unsigned exponent : 8; unsigned sign : 1; };
struct Parts { int kind; unsigned sign; int exponent; unsigned fraction; };

void __unpack_f(const struct Bits *source, struct Parts *parts)
{
    unsigned fraction = source->fraction;
    int exponent = source->exponent;
    parts->sign = source->sign;
    if (exponent == 0) {
        if (fraction == 0) {
            parts->kind = 2;
        } else {
            parts->exponent = -126;
            fraction <<= 7;
            parts->kind = 3;
            while (fraction < 0x40000000) {
                fraction <<= 1;
                parts->exponent--;
            }
            parts->fraction = fraction;
        }
    } else if (exponent == 0xFF) {
        if (fraction == 0) {
            parts->kind = 4;
        } else {
            if (fraction & 0x100000)
                parts->kind = 1;
            else
                parts->kind = 0;
            parts->fraction = fraction;
        }
    } else {
        parts->exponent = exponent - 127;
        parts->kind = 3;
        parts->fraction = (fraction << 7) | 0x40000000;
    }
}
