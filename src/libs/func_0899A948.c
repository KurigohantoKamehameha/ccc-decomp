struct AdpcmState { short prev1, prev2; };

extern signed char D_08A272E8[2][5];

#define MAX(a, b) __builtin_allegrex_max(a, b)
#define MIN(a, b) __builtin_allegrex_min(a, b)

int func_0899A948(short *out, const unsigned char *in, struct AdpcmState *st)
{
    int shift, filter, flag, result, first, second;
    int coef2, coef1, prev1, prev2, i, pos;

    flag = in[0];
    filter = flag >> 4;
    shift = flag & 0xF;
    flag = in[1];
    prev1 = st->prev1;
    prev2 = st->prev2;
    coef1 = D_08A272E8[0][filter];
    coef2 = D_08A272E8[1][filter];
    pos = 2;
    if (flag == 7) {
        result = 7;
    } else {
        for (i = 0; i < 14; i++) {
            second = ((const signed char *)in)[pos++];
            prev2 = prev1 * coef1 + prev2 * coef2;
            first = (second << 28) >> (shift + 10);
            first += prev2;
            first >>= 6;
            first = MAX(first, -0x8000);
            first = MIN(first, 0x7FFF);
            *out++ = first;
            prev2 = first;
            second &= ~0xF;
            second <<= 14 - shift;
            second += first * coef1 + prev1 * coef2;
            second >>= 6;
            second = MAX(second, -0x8000);
            second = MIN(second, 0x7FFF);
            prev1 = second;
            *out++ = prev1;
        }
        st->prev1 = second;
        result = flag;
        st->prev2 = first;
    }
    return result;
}
