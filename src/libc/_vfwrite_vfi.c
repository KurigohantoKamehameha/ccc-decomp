extern int Crt_Write(int, const char *, int);
extern char D_08AF2BBC[];
extern char *D_08A2C03C;
extern int D_08A2C038;

unsigned _vfwrite_vfi(int file, const char *text, unsigned size, int flush)
{
    unsigned i;
    if (flush == 1) {
        Crt_Write(file, D_08AF2BBC, D_08A2C038);
        D_08A2C038 = 0;
        D_08A2C03C = D_08AF2BBC;
        return;
    }
    for (i = 0; i < size; i++) {
        *D_08A2C03C = text[i];
        D_08A2C03C++;
        D_08A2C038++;
        if (D_08A2C038 >= 0x80) {
            int written = Crt_Write(file, D_08AF2BBC, D_08A2C038);
            D_08A2C03C = D_08AF2BBC;
            D_08A2C038 = 0;
            if (written == 0)
                return 0;
        }
    }
    return i;
}
