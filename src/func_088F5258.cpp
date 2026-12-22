struct __attribute__((aligned(16))) V { float x, y, z; int w; };
inline void Set(V *d, const V &a, const V &b, const V &c, const V &e) { d[0] = a; d[1] = b; d[2] = c; d[3] = e; }
extern "C" V *func_088F5258(V *d, V *s, int k)
{
    switch (k) {
    case 0: d[0] = s[0]; d[1] = s[2]; d[2] = s[3]; d[3] = s[1]; break;
    case 1: d[0] = s[4]; d[1] = s[5]; d[2] = s[7]; d[3] = s[6]; break;
    case 2: d[0] = s[0]; d[1] = s[4]; d[2] = s[6]; d[3] = s[2]; break;
    case 3: d[0] = s[1]; d[1] = s[3]; d[2] = s[7]; d[3] = s[5]; break;
    case 4: d[0] = s[2]; d[1] = s[6]; d[2] = s[7]; d[3] = s[3]; break;
    case 5: d[0] = s[0]; d[1] = s[1]; d[2] = s[5]; d[3] = s[4]; break;
    }
    return d;
}