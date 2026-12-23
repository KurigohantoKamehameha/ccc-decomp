#ifdef __cplusplus
extern "C" {
#endif
extern void *D_08A2A164;
long long func_0897EACC(void *, long long, int);
long long func_0897EF9C(void *, long long, void *, long long);
int sceMpegQueryStreamOffset(void *, void *, void *);
int sceMpegQueryStreamSize(void *, void *);
int Movie_QueryStream(void *mpeg, int p1, void *size, void *offset) {
    char buf[0x800];
    int r = 0;
    if (func_0897EACC(D_08A2A164, 0LL, 0) < 0LL) r = -1;
    if (r != -1) {
        if ((int)func_0897EF9C(D_08A2A164, 0x800, buf, 0x800) < 0x800) r = -1;
    }
    if (r != -1) {
        if (sceMpegQueryStreamOffset(mpeg, buf, offset) != 0) r = -1;
    }
    if (r != -1) {
        if (sceMpegQueryStreamSize(buf, size) != 0) r = -1;
    }
    if (r != -1) {
        if (func_0897EACC(D_08A2A164, 0LL, 0) < 0LL) r = -1;
    }
    return r;
}
#ifdef __cplusplus
}
#endif
