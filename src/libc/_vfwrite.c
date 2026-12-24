extern int Crt_Write(int, const char *, int);
extern char D_08AF2B3C[];
extern char *D_08A2C034;
extern int D_08A2C030;

unsigned _vfwrite(int file, const char *text, unsigned size, int flush)
{
    unsigned i;
    if (flush == 1) {
        Crt_Write(file, D_08AF2B3C, D_08A2C030);
        D_08A2C030 = 0;
        D_08A2C034 = D_08AF2B3C;
        return;
    }
    for (i = 0; i < size; i++) {
        *D_08A2C034 = text[i];
        D_08A2C034++;
        D_08A2C030++;
        if (D_08A2C030 >= 0x80) {
            int written = Crt_Write(file, D_08AF2B3C, D_08A2C030);
            D_08A2C034 = D_08AF2B3C;
            D_08A2C030 = 0;
            if (written == 0)
                return 0;
        }
    }
    return i;
}
