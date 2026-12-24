struct Bits { unsigned long long fraction : 52; unsigned exponent : 11; unsigned sign : 1; };
enum Kind { SIGNALING, QUIET, ZERO, NUMBER, INFINITE };
struct Parts { enum Kind kind; unsigned sign; int exponent; unsigned long long fraction; };

void __unpack_d(const struct Bits *source, struct Parts *parts)
{
    unsigned long long fraction = source->fraction;
    int exponent = source->exponent;
    parts->sign = source->sign;
    if (exponent == 0) {
        if (fraction == 0) {
            parts->kind = 2;
        } else {
            parts->exponent = -1022;
            fraction <<= 8;
            parts->kind = 3;
            while (fraction < 0x1000000000000000ULL) {
                fraction <<= 1;
                parts->exponent--;
            }
            parts->fraction = fraction;
        }
    } else if (exponent == 0x7FF) {
        if (fraction == 0) {
            parts->kind = 4;
        } else {
            if (fraction & 0x8000000000000ULL)
                parts->kind = 1;
            else
                parts->kind = 0;
            parts->fraction = fraction;
        }
    } else {
        parts->exponent = exponent - 1023;
        parts->kind = 3;
        parts->fraction = (fraction << 8) | 0x1000000000000000ULL;
    }
}
