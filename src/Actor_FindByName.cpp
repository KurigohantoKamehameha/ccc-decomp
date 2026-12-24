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
extern M2C_UNK s_player_2;
extern M2C_UNK s_master;
extern M2C_UNK s_servant;
extern M2C_UNK s_tplayer;
extern M2C_UNK s_tmaster;
extern M2C_UNK s_tservant;
extern M2C_UNK s_talkchar;

s32 Actor_FindByName(s32 name)
{
    s32 temp_v0;
    s32 temp_v0_2;

    if (strcmp(&s_player_2, name) != 0) {
        if (strcmp(&s_master, name) != 0) {
            if (strcmp(&s_servant, name) != 0) {
                if (strcmp(&s_tplayer, name) != 0) {
                    if (strcmp(&s_tmaster, name) != 0) {
                        if (strcmp(&s_tservant, name) != 0) {
                            if (strcmp(&s_talkchar, name) != 0) {
                                temp_v0 = Actor_FindByExactName(name);
                                if (temp_v0 == 0) {
                                    temp_v0_2 = Chara_FindIdByName(name);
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
