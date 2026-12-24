struct Bits { unsigned fraction : 23; unsigned exponent : 8; unsigned sign : 1; };
union Value { float value; struct Bits bits; };
struct Parts { int kind; unsigned sign; int exponent; unsigned fraction; };

static inline int isNan(const struct Parts *parts) { return parts->kind == 0 || parts->kind == 1; }
static inline int isInfinite(const struct Parts *parts) { return parts->kind == 4; }
static inline int isZero(const struct Parts *parts) { return parts->kind == 2; }

float __pack_f(const struct Parts *parts)
{
    union Value result;
    unsigned fraction = parts->fraction;
    unsigned sign = parts->sign;
    int exponent = 0;
    if (isNan(parts)) {
        exponent = 0xFF;
        fraction |= 0x100000;
    } else if (isInfinite(parts)) {
        exponent = 0xFF;
        fraction = 0;
    } else if (isZero(parts)) {
        exponent = 0;
        fraction = 0;
    } else if (fraction == 0) {
        exponent = 0;
    } else {
        if (parts->exponent < -126) {
            int shift = -126 - parts->exponent;
            exponent = 0;
            if (shift > 25) {
                fraction = 0;
            } else {
                int lost = (fraction & ((1 << shift) - 1)) != 0;
                fraction = (fraction >> shift) | lost;
            }
            if ((fraction & 0x7F) == 0x40) {
                if (fraction & 0x80)
                    fraction += 0x40;
            } else {
                fraction += 0x3F;
            }
            if (fraction >= 0x40000000)
                exponent = 1;
            fraction >>= 7;
        } else if (parts->exponent > 127) {
            exponent = 0xFF;
            fraction = 0;
        } else {
            exponent = parts->exponent + 127;
            if ((fraction & 0x7F) == 0x40) {
                if (fraction & 0x80)
                    fraction += 0x40;
            } else {
                fraction += 0x3F;
            }
            if (fraction >= 0x80000000) {
                fraction >>= 1;
                exponent++;
            }
            fraction >>= 7;
        }
    }
    result.bits.fraction = fraction;
    result.bits.exponent = exponent;
    result.bits.sign = sign;
    return result.value;
}
