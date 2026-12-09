struct S0 { char pad0[0x44]; void *f44; char pad48[0x8]; char f50[0x60]; char fB0[0x60]; char f110[0x60]; char f170[0x60]; char f1D0[0x280]; char f450[0x280]; char f6D0[0x190]; char f860[0x280]; char fAE0[0x410]; char fEF0[0xF0]; char fFE0[0xF0]; char f10D0[0x50]; char f1120[0xF0]; char f1210[0x30]; char f1240[0x60]; char f12A0[0x60]; int f1300; int f1304; int f1308; int f130C; int f1310; char f1314[0xC]; char f1320[0x60C]; char f192C[0x810]; char f213C[0x4084]; char f61C0[0x90]; int f6250; int f6254; signed char f6258; };
struct S1 { char pad0[0x190C]; int f190C; };
int Layout_Init(void *);
int List_Init(void *, int);
int List_PushBack(int, void *, int);
int __vec_new(void *, int, int, int (*)(void *));
int func_08805588(void *);
int func_088056D4(int);
int func_0887BD88(void *);
int func_0887C678(void *);
int func_0888CD5C(void *);
int func_08893FE4(int);
int func_0889C9AC(void *);
int func_088B9400(void *);
int func_0890F160(void *, int);
int func_089A0E4C(void *);
int func_089A0FAC(void *, int *, int);
extern int D_089B64A0;
extern int D_08A29A48;
extern int D_08A2C708;

void *InfoMatrix_Init(struct S0 *arg0, int arg1, int arg2) {
    int temp_a2;
    int var_a1;
    void *temp_s2;
    struct S1 *var_a0;

    List_Init(arg0, 0);
    arg0->f44 = &D_08A2C708;
    Layout_Init(arg0->f50);
    Layout_Init(arg0->fB0);
    Layout_Init(arg0->f110);
    Layout_Init(arg0->f170);
    __vec_new(arg0->f1D0, 8, 0x50, func_088B9400);
    __vec_new(arg0->f450, 8, 0x50, func_088B9400);
    __vec_new(arg0->f6D0, 5, 0x50, func_088B9400);
    __vec_new(arg0->f860, 8, 0x50, func_088B9400);
    __vec_new(arg0->fAE0, 0xD, 0x50, func_088B9400);
    __vec_new(arg0->fEF0, 3, 0x50, func_088B9400);
    __vec_new(arg0->fFE0, 3, 0x50, func_088B9400);
    func_088B9400(arg0->f10D0);
    __vec_new(arg0->f1120, 3, 0x50, func_088B9400);
    temp_s2 = arg0->f1210;
    func_089A0E4C(temp_s2);
    func_0888CD5C(arg0->f1240);
    func_0888CD5C(arg0->f12A0);
    arg0->f1300 = 0;
    arg0->f1304 = 0;
    arg0->f1308 = 0;
    arg0->f130C = 0;
    arg0->f1310 = arg1;
    func_08805588(arg0->f1314);
    func_0887BD88(arg0->f1320);
    func_0887C678(arg0->f192C);
    __vec_new(arg0->f213C, 8, 0x810, func_0887C678);
    func_0889C9AC(arg0->f61C0);
    arg0->f6250 = 0;
    arg0->f6254 = arg2;
    arg0->f6258 = 0;
    var_a1 = 0;
    var_a0 = arg0;
    do {
        var_a0->f190C = 0;
        var_a1 += 1;
        temp_a2 = var_a1 < 8;
        var_a0 = (void *)((signed char *)var_a0 + 4);
    } while (temp_a2 != 0);
    List_PushBack(D_08A29A48, arg0, temp_a2);
    func_0890F160(arg0, 7);
    func_089A0FAC(temp_s2, &D_089B64A0, 0);
    func_08893FE4(0);
    if (arg0->f1310 == 1) {
        func_088056D4(1);
    }
    return arg0;
}
