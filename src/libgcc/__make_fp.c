struct FloatParts {
    int kind;
    unsigned sign;
    int exponent;
    unsigned fraction;
};

extern float __pack_f(struct FloatParts *);

float __make_fp(int kind, unsigned sign, int exponent, unsigned fraction)
{
    struct FloatParts parts;
    parts.kind = kind;
    parts.sign = sign;
    parts.exponent = exponent;
    parts.fraction = fraction;
    return __pack_f(&parts);
}
