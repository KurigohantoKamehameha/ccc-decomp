typedef union { float value; unsigned word; } F;
extern float fabsf(float), func_0898AFD4(float);
static const float
one = 1.0000000000e+00, huge = 1.000e+30,
pio2_hi = 1.570796251296997, pio2_lo = 7.549789415861596e-08, pio4_hi = 0.7853981852531433,
pS0 = 0.1666666716337204, pS1 = -0.32556581497192383, pS2 = 0.20121252536773682, pS3 = -0.0400555357336998, pS4 = 0.0007915350142866373, pS5 = 3.479330916889012e-05,
qS1 = -2.403394937515259, qS2 = 2.0209457874298096, qS3 = -0.6882839798927307, qS4 = 0.07703815400600433;
float __ieee754_asinf(float x)
{
    float t, w, p, q, c, r, s; int hx, ix;
    do { F u; u.value = x; hx = u.word; } while (0);
    ix = hx & 0x7fffffff;
    if (ix == 0x3f800000) return x * pio2_hi + x * pio2_lo;
    else if (ix > 0x3f800000) return (x - x) / (x - x);
    else if (ix < 0x3f000000) {
        if (ix < 0x32000000) { if (huge + x > one) return x; }
        else t = x * x;
        p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
        q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
        w = p / q;
        return x + x * w;
    }
    w = one - fabsf(x);
    t = w * (float)0.5;
    p = t * (pS0 + t * (pS1 + t * (pS2 + t * (pS3 + t * (pS4 + t * pS5)))));
    q = one + t * (qS1 + t * (qS2 + t * (qS3 + t * qS4)));
    s = func_0898AFD4(t);
    if (ix >= 0x3F79999A) {
        w = p / q;
        t = pio2_hi - ((float)2.0 * (s + s * w) - pio2_lo);
    } else {
        int iw;
        w = s;
        do { F u; u.value = w; iw = u.word; } while (0);
        do { F u; u.word = iw & 0xfffff000; w = u.value; } while (0);
        c = (t - w * w) / (s + w);
        r = p / q;
        p = (float)2.0 * s * r - (pio2_lo - (float)2.0 * c);
        q = pio4_hi - (float)2.0 * w;
        t = pio4_hi - (p - q);
    }
    if (hx > 0) return t; else return -t;
}

