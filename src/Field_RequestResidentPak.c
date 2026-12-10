typedef struct BgField { char pad0[0x1AC]; int res; } BgField;
extern char D_08A20220[1], D_08A20238[1];
extern unsigned char D_08A2B614;
int func_0896B124(int id);
int func_0896B24C(int id);
BgField *BgField_Get(void);
int sprintf(char *buf, const char *fmt, ...);
void Pak_Request(char *path, int a, int b, int c, int d);
int Field_RequestResidentPak(int id)
{
    char a[256], b[256];
    int k;
    BgField *bg;
    if (func_0896B124(id) != 0 || func_0896B24C(id) != 0) {
        bg = BgField_Get();
        if (bg != 0) {
            k = 1;
            if (bg->res == k)
                return 0;
            bg->res = k;
            sprintf(a, D_08A20220);
            Pak_Request(a, 0, -1, 0, 0);
        }
    } else {
        bg = BgField_Get();
        if (bg != 0) {
            k = 2;
            if (bg->res == k)
                return 0;
            bg->res = k;
            sprintf(b, D_08A20238);
            Pak_Request(b, 0, -1, 0, 0);
        }
    }
    {
        int r = 1;
        D_08A2B614 = r;
        return r;
    }
}
