extern char D_08AF2A98[];
extern char D_08A26740[], D_08A26748[], D_08A2674C[];
char *strcpy(char *, const char *);
double func_089920A4(double);
double func_089922FC(double, double);
int strround(char *, int);
char *itoa(int, char *, int);

char *fftoa(double x, int prec, char fmt, int strip, char *sign)
{
    char *buf = D_08AF2A98;
    char *dp;
    int an, nd, e, ei, cdigit, m;
    double v, eps;
    double u = x;
    unsigned lo = ((unsigned *)&u)[0];
    unsigned hi = ((unsigned *)&u)[1] & 0xFFFFF;
    unsigned ex = (((unsigned *)&u)[1] >> 20);
    unsigned sg = ex & 0x800;
    ex &= 0x7FF;
    if (ex == 0x7FF) {
        if ((hi | lo) == 0) {
            if (sg) strcpy(buf, D_08A26740);
            else strcpy(buf, D_08A26748);
        } else strcpy(buf, D_08A2674C);
        return buf;
    }
    nd = prec;
    an = 0;
    if (x < 0.0) {
        if (sign) {
            *sign = '-';
            dp = buf;
        } else {
            D_08AF2A98[0] = '-';
            dp = buf + 1;
        }
        x = -x;
    } else dp = buf;
    if (x >= 1.0) {
        double ip = func_089920A4(x);
        x -= ip;
        do {
            if (an >= 163) break;
            cdigit = (int)func_089922FC(ip, 10.0);
            dp[an++] = cdigit + '0';
            ip = (ip - cdigit) / 10.0;
        } while (ip >= 1.0);
        {
            int b;
            for (b = an, cdigit = 0; cdigit < --b; cdigit++) {
                char t = dp[cdigit];
                dp[cdigit] = dp[b];
                dp[b] = t;
            }
        }
    }
    e = an;
    if (an == 0) {
        if (fmt != 'f') {
            if (x != 0.0) {
                while ((x *= 10.0) < 1.0 && e >= -1020) e--;
                e--;
            }
            if (x >= 1.0) {
                nd++;
                x /= 10.0;
            }
        } else dp[an++] = '0';
    }
    m = nd;
    v = x * 10.0;
    if (e >= 0) {
        if (fmt == 'f') m = nd + (e > 0 ? e : 1);
        else m = nd + 1;
    }
    int elen = m;
    // 2^-54: the digit loop stops once the rest is below double precision
    eps = 5.551115123125783e-17;
    for (;;) {
        double t = v;
        cdigit = (int)t;
        x = t - cdigit;
        eps = eps * 10.0;
        if (!(an < m) || eps > x || x > 1.0 - eps) break;
        dp[an++] = cdigit + '0';
        v = x * 10.0;
    }
    if (x >= 0.5) cdigit++;
    dp[an++] = cdigit + '0';
    while (an <= m) dp[an++] = '0';
    if (!strround(dp, m + 1)) {
        dp[0] = '1';
        elen = m + 1;
        e++;
    }
    if (prec != 0) {
        int fpos = fmt == 'f' ? (e > 0 ? e : 1) : 1;
        for (an = elen; an > fpos; an--) dp[an] = dp[an - 1];
        dp[fpos] = '.';
    } else elen--;
    if (strip) {
        while (elen && dp[elen] == '0') elen--;
        if (dp[elen] == '.') elen--;
    }
    if (fmt != 'f') {
        ei = elen + 1;
        dp[ei] = fmt;
        if (e >= 0) {
            dp[++ei] = '+';
            if (e) e--;
            if (e < 10) dp[++ei] = '0';
        } else if (e < 0) {
            dp[++ei] = '-';
            if (e >= -9) dp[++ei] = '0';
            e = -e;
        }
        ei++;
        itoa(e, dp + ei, 10);
    } else dp[elen + 1] = 0;
    return buf;
}
