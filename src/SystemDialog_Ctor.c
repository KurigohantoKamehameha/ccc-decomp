typedef struct S_List_Init_p0 { int f0; int f4; signed char pad8[0x8]; int f10; unsigned char f14; unsigned char f15; signed char pad16[0xE]; unsigned char f24; unsigned char f25; signed char pad26[0x2]; int f28; signed char pad2C[0x8]; unsigned char f34; unsigned char f35; signed char pad36[0x2]; int f38; int f3C; int f40; int f44; } S_List_Init_p0;
typedef struct S_List_PushBack_p0 { signed char pad0[0x4]; int f4; signed char pad8[0xD]; unsigned char f15; signed char pad16[0x12]; int f28; } S_List_PushBack_p0;
typedef struct S_List_PushBack_p1 { signed char pad0[0x10]; int f10; signed char pad14[0x14]; int f28; } S_List_PushBack_p1;
typedef struct S_func_08914598_p0 { signed char pad0[0x44]; int f44; int f48; int f4C; } S_func_08914598_p0;
extern S_List_PushBack_p0 *D_08A29A48;
extern S_func_08914598_p0 *D_08A29B10;
extern int D_08A2D138;

int SystemDialog_Ctor(S_func_08914598_p0 *p0) {
    S_List_PushBack_p1 *temp_v0;
    S_List_PushBack_p1 *temp_v0_2;
    S_List_PushBack_p1 *var_s1;
    S_List_PushBack_p1 *var_s3;

    List_Init((S_List_Init_p0 *) p0, 0);
    p0->f44 = (int) &D_08A2D138;
    D_08A29B10 = p0;
    List_PushBack(D_08A29A48, (S_List_PushBack_p1 *) p0);
    var_s1 = 0;
    temp_v0 = Mem_New(0x694U);
    if (temp_v0 != 0) {
        SaveDialogTask_Ctor(temp_v0);
        var_s1 = temp_v0;
    }
    p0->f48 = (int) var_s1;
    List_PushBack((S_List_PushBack_p0 *) D_08A29B10, var_s1);
    var_s3 = 0;
    temp_v0_2 = Mem_New(0x318U);
    if (temp_v0_2 != 0) {
        MsgDialogTask_Ctor(temp_v0_2);
        var_s3 = temp_v0_2;
    }
    p0->f4C = (int) var_s3;
    List_PushBack((S_List_PushBack_p0 *) D_08A29B10, var_s3);
    return (int) p0;
}
