extern void func_08966A9C(int, int, int, int);
extern int func_08966F3C(int, int, int);
void func_08966CB4(int a0, int a1, int a2, int a3) {
    switch (a1) {
    case 3:
        func_08966A9C(a0, a1, 0x12C, 0x1000);
        break;
    case 4:
        func_08966A9C(a0, a1, 0x12C, 0x2000);
        break;
    case 0x64:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x1);
        break;
    case 0x65:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x2);
        break;
    case 0x66:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x4);
        break;
    case 0x67:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x8);
        break;
    case 0x68:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x10);
        break;
    case 0x69:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x20);
        break;
    case 0x6A:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x40);
        break;
    case 0x6B:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x80);
        break;
    case 0x6C:
        func_08966A9C(a0, a1, func_08966F3C(0xE10, a2, a3), 0x100);
        break;
    case 0x6E:
        func_08966A9C(a0, a1, -1, 0x200);
        break;
    case 0x6F:
        func_08966A9C(a0, a1, -1, 0x400);
        break;
    case 0x70:
        func_08966A9C(a0, a1, -1, 0x800);
        break;
    }
}
