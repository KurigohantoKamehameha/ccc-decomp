struct Header { long long f00; int f08; int pad0C; long long f10; long long f18; long long f20; long long f28; long long f30; long long f38; long long f40; long long f48; long long f50; int f58; int f5C; int f60; int f64; int pad68[2]; int f70; short f74; short f76; int pad78[2]; short f80; short f82; short f84; int f88; int f8C; int f90; int f94; int f98; };
struct Owner { int f00; int f04; };
extern int func_08980B38(void *) __attribute__((pure));
extern unsigned func_08980B94(void *) __attribute__((pure));
extern int func_08980B88(void *) __attribute__((pure));
extern void *func_08986D70(void *, void *, unsigned);
extern void func_08986F98(void *);
extern long long func_08980954(void *, int, const char *);
extern int func_089809B8(void *, int, const char *);
extern unsigned short func_08980A10(void *, int, const char *);
extern int func_08980A68(void *, int, const char *);
extern const char D_08A24A78[], D_08A24A88[], D_08A24A98[], D_08A24AA4[], D_08A24AB0[], D_08A24AB8[], D_08A24AC4[], D_08A24AD0[], D_08A24ADC[], D_08A24AE8[], D_08A24AF4[], D_08A24B00[], D_08A24B08[], D_08A24B10[], D_08A24A70[], D_08A24B1C[], D_08A24B24[], D_08A24B28[], D_08A24B30[], D_08A24B38[], D_08A24B40[], D_08A24B48[], D_08A24B50[], D_08A24B58[], D_08A24B60[], D_08A24B68[];

int func_0898365C(struct Owner *owner, struct Header *header, unsigned char *packet, void *work)
{
    unsigned size, i;
    void *table;
    if (func_08980B38(packet) != 1)
        return 2;
    size = func_08980B94(packet);
    if (size + 0x10 > 0x800)
        return 1;
    if (func_08980B88(packet) == 1) {
        unsigned char *data = packet + 0x10;
        unsigned key = 0x655F;
        for (i = 0; i < size; i++) {
            *data ^= key;
            data++;
            key *= 0x4115;
        }
    }
    table = func_08986D70(work, packet + 0x10, size);
    if (table == 0)
        return 3;
    header->f00 = func_08980954(table, 0, D_08A24A78);
    header->f08 = func_08980954(table, 0, D_08A24A88);
    header->f10 = func_08980954(table, 0, D_08A24A98);
    header->f18 = func_08980954(table, 0, D_08A24AA4);
    header->f20 = func_08980954(table, 0, D_08A24AB0);
    header->f28 = func_08980954(table, 0, D_08A24AB8);
    header->f30 = func_08980954(table, 0, D_08A24AC4);
    header->f38 = func_08980954(table, 0, D_08A24AD0);
    header->f40 = func_08980954(table, 0, D_08A24ADC);
    header->f48 = func_08980954(table, 0, D_08A24AE8);
    header->f50 = func_08980954(table, 0, D_08A24AF4);
    header->f70 = func_089809B8(table, 0, D_08A24B00);
    header->f74 = func_08980A10(table, 0, D_08A24B08);
    header->f76 = func_08980A10(table, 0, D_08A24B10);
    header->f80 = func_08980A10(table, 0, D_08A24A70);
    header->f82 = func_08980A10(table, 0, D_08A24B1C);
    header->f84 = func_08980A10(table, 0, D_08A24B24);
    header->f88 = func_089809B8(table, 0, D_08A24B28);
    header->f94 = func_08980A68(table, 0, D_08A24B30);
    header->f98 = func_08980A68(table, 0, D_08A24B38);
    header->f58 = func_089809B8(table, 0, D_08A24B40);
    header->f5C = func_089809B8(table, 0, D_08A24B48);
    header->f60 = func_089809B8(table, 0, D_08A24B50);
    header->f8C = func_089809B8(table, 0, D_08A24B58);
    header->f90 = func_089809B8(table, 0, D_08A24B60);
    header->f64 = owner->f04 = func_089809B8(table, 0, D_08A24B68);
    func_08986F98(table);
    return 0;
}
