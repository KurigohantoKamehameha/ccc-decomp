#ifdef __cplusplus
extern "C" {
#endif
int FieldTrigger_GetCurrentActor(void);
int Actor_FindByKind(int);
int Actor_FindById(int);
int Chara_FindIdByName(int);
int Actor_FindByExactName(int);
int strcmp(int *, int);
extern int s_player_2;
extern int s_master;
extern int s_servant;
extern int s_tplayer;
extern int s_tmaster;
extern int s_tservant;
extern int s_talkchar;

int Actor_FindByName(int name)
{
    int temp_v0;
    int temp_v0_2;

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
