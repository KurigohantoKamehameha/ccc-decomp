typedef struct {
    char pad00[0x1B0];
    unsigned int f1B0;
    char pad1B4[0x33C];
    int f4F0;
    char pad4F4[0xC0];
    int f5B4;
} Menu;
typedef struct {
    char pad00[8];
    int f08;
    char pad0C[0x18];
    int f24;
} Save;
extern "C" {
extern Save g_Save;
int func_088CDF44(Menu *);
int func_088CDF7C(Menu *);
int func_088CDFB4(Menu *);
int func_088BD28C(int);
int func_088BD49C(int);
int func_088BD3BC(int);
}
static inline int GetCase2(void) {
    int r = 0;
    switch (g_Save.f08) {
    case 0:
        r = func_088BD28C(0);
        if (func_088BD49C(0) | func_088BD3BC(0)) {
            r++;
        }
        break;
    case 1:
        r = func_088BD28C(1);
        if (func_088BD49C(1) | func_088BD3BC(1)) {
            r++;
        }
        break;
    default:
        break;
    }
    return r;
}
static inline int GetCase3(void) {
    int r = 0;
    switch (g_Save.f24) {
    case 0x11:
        r = func_088BD28C(0x11);
        break;
    case 0x12:
        r = func_088BD28C(0x12);
        break;
    case 0x13:
        r = func_088BD28C(0x13);
        break;
    case 0x14:
        r = func_088BD28C(0x14);
        break;
    default:
        break;
    }
    return r;
}
extern "C" int func_088D2EC4(Menu *a0) {
    int r = 0;
    switch (a0->f1B0) {
    case 0:
        r = 1;
        if (func_088CDF44(a0)) {
            r++;
        }
        if (func_088CDF7C(a0)) {
            r++;
        }
        if (func_088CDFB4(a0)) {
            r++;
        }
        break;
    case 1:
        r = 2;
        break;
    case 2:
        r = GetCase2();
        break;
    case 3:
        r = GetCase3();
        break;
    case 4:
        r = 0;
        switch (g_Save.f08) {
        case 0:
            if (func_088BD49C(0)) {
                r++;
            }
            if (func_088BD3BC(0)) {
                r++;
            }
            break;
        case 1:
            if (func_088BD49C(1)) {
                r++;
            }
            if (func_088BD3BC(1)) {
                r++;
            }
            break;
        }
        r--;
        break;
    case 5:
        r = 2;
        break;
    case 6:
        r = 11;
        break;
    case 7:
        r = a0->f4F0 - 1;
        break;
    case 8:
        r = 11;
        break;
    case 9:
        r = a0->f5B4 - 1;
        break;
    case 10:
        r = 11;
        break;
    }
    if (r < 0) {
        r = 0;
    }
    return r;
}
