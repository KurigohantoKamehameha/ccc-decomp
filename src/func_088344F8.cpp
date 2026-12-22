struct Side { int cmd[6]; int f18[6]; unsigned char used[6]; unsigned char f36[6]; char p[0xD0]; };
struct Battle { char p[0xF4]; int units[4]; Side side[2]; };
extern "C" { int func_08833CA8(int); void func_0883466C(Battle *, int, int *, int); int func_08834964(Battle *, int, int, int); int rand(void); }
struct Rn { unsigned int s; Rn() : s(rand()) {} unsigned short Next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" void func_088344F8(Battle *b, int i)
{
    if (b->units[i]) {
        int n = func_08833CA8(func_08834964(b, i, 3, 0));
        int ids[6];
        ids[0] = 0;
        ids[1] = 1;
        ids[2] = 2;
        ids[3] = 3;
        ids[4] = 4;
        ids[5] = 5;
        func_0883466C(b, i, ids, n);
        Rn g;
        for (int j = 0; j < 6; j++) {
            b->side[i].used[j] = 1;
            for (int k = 0; k < n; k++)
                if (j == ids[k]) {
                    b->side[i].used[j] = 0;
                    break;
                }
            bool x = 0;
            if (b->side[i].used[j])
                x = g.Next() % 100 < 51;
            b->side[i].f36[j] = x;
        }
    }
}
