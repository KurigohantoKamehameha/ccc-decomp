typedef int s32; typedef unsigned int u32; typedef short s16; typedef unsigned short u16;
typedef signed char s8; typedef unsigned char u8; typedef float f32; typedef double f64;
typedef long long s64; typedef unsigned long long u64;

typedef s32 M2C_UNK;

#ifdef __cplusplus
extern "C" {
#endif
int FieldTrigger_GetCurrentActor(void);
s32 Actor_FindByKind(M2C_UNK);
s32 Actor_FindById(s32);
s32 Chara_FindIdByName(s32);
s32 Actor_FindByExactName(s32);
s32 strcmp(M2C_UNK *, s32);
extern M2C_UNK D_089AFD64;
extern M2C_UNK D_089AFD6C;
extern M2C_UNK D_089AFD74;
extern M2C_UNK D_089AFD7C;
extern M2C_UNK D_089AFD84;
extern M2C_UNK D_089AFD8C;
extern M2C_UNK D_089AFD98;

s32 Actor_FindByName(s32 arg0) {
    s32 temp_v0;
    s32 temp_v0_2;

    if (strcmp(&D_089AFD64, arg0) != 0) {
        if (strcmp(&D_089AFD6C, arg0) != 0) {
            if (strcmp(&D_089AFD74, arg0) != 0) {
                if (strcmp(&D_089AFD7C, arg0) != 0) {
                    if (strcmp(&D_089AFD84, arg0) != 0) {
                        if (strcmp(&D_089AFD8C, arg0) != 0) {
                            if (strcmp(&D_089AFD98, arg0) != 0) {
                                temp_v0 = Actor_FindByExactName(arg0);
                                if (temp_v0 == 0) {
                                    temp_v0_2 = Chara_FindIdByName(arg0);
                                    if (temp_v0_2 != -1) {
                                        return Actor_FindById(temp_v0_2);
                                    }
                                    return 0;
                                }
                                return temp_v0;
                            }
                            return FieldTrigger_GetCurrentActor();
                        }
                        return Actor_FindByKind(3);
                    }
                    return Actor_FindByKind(2);
                }
                return Actor_FindByKind(2);
            }
            return Actor_FindByKind(1);
        }
        return Actor_FindByKind(0);
    }
    return Actor_FindByKind(0);
}

#ifdef __cplusplus
}
#endif
