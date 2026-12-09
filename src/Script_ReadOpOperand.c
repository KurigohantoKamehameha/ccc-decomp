struct D { char p[0x4C]; int *f4C; };
struct VM { char p[0xD4]; struct D *fD4; };
int Script_MemRef(struct VM *, int, int);
int *Script_ReadOpOperand(struct VM *vm, int *ip, int *out){ switch (ip[1]) { case 0: case 1: *out = (int)&ip[2]; break; case 2: *out = Script_MemRef(vm, ip[2] >> 24, ip[2] & 0xFFFFFF); break; case 3: *out = (int)&vm->fD4->f4C[ip[2]]; break; } return ip + 3; }
