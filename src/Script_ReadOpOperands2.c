struct D { char p[0x4C]; int *f4C; };
struct VM { char p[0xD4]; struct D *fD4; };
int Script_MemRef(struct VM *, int, int);
int *Script_ReadOpOperands2(struct VM *vm, int *ip, int *a, int *b)
{
    switch (ip[1]) {
    case 0: case 1: *a = (int)&ip[2]; break;
    case 2: *a = Script_MemRef(vm, ip[2] >> 24, ip[2] & 0xFFFFFF); break;
    case 3: *a = (int)&vm->fD4->f4C[ip[2]]; break;
    }
    switch (ip[3]) {
    case 0: case 1: *b = (int)&ip[4]; break;
    case 2: *b = Script_MemRef(vm, ip[4] >> 24, ip[4] & 0xFFFFFF); break;
    case 3: *b = (int)&vm->fD4->f4C[ip[4]]; break;
    }
    return ip + 5;
}
