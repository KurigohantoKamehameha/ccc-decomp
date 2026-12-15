extern "C" unsigned int func_088F00D8(unsigned int** pp);
extern "C" int func_088F00F0(unsigned int** pp);
extern "C" unsigned int* func_088F0118(unsigned int** pp);
extern "C" char* func_088F0138(unsigned int** pp, int i)
{
    int j; unsigned int* hdr; int n; int pad; char* p;
    if (func_088F0118(pp)[i] == 0) return 0;
    hdr = *pp;
    n = func_088F00D8(pp);
    pad = func_088F00F0(pp) << 6;
    p = (char*)(hdr + n + 1);
    if (i >= n) return 0;
    { int hs = (n + 1) * sizeof(int); p += ((hs + 15) & ~15) - hs; }
    for (j = 0; j < i; j++) { int s = hdr[j + 1] + pad; p += s; }
    return p + pad;
}
