#ifdef __cplusplus
extern "C" {
#endif
extern void *D_08A2A164;
long long func_0897EF9C(void *, long long, void *, long long);
int Movie_ReadSectors(void *buf, int sectors) {
    int size = 0x800;

    int n = (int)func_0897EF9C(D_08A2A164, sectors * size, buf, sectors * size);
    if (n < 0) return n;
    if (n % size) return -1;
    return n / size;
}
#ifdef __cplusplus
}
#endif
