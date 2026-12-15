extern "C" unsigned int func_088F00D8(unsigned int** pp);
extern "C" int func_088F00F0(unsigned int** pp);
extern "C" char* func_088F0230(unsigned int** pp, int i)
{
    unsigned int* hdr = *pp; int j; int n; int pad; char* p;
    n = func_088F00D8(pp);
    pad = func_088F00F0(pp) << 6;
    if (pad == 0 || i >= n) return 0;
    p = (char*)(hdr + n + 1);
    { int hs = (n + 1) * sizeof(int); p += ((hs + 15) & ~15) - hs; }
    for (j = 0; j < i; j++) { int s = hdr[j + 1] + pad; p += s; }
    return p;
}
