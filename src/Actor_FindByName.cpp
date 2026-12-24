#include "game/actor.h"

extern "C" {
Actor *FieldTrigger_GetCurrentActor(void);
Actor *Actor_FindByKind(int);
Actor *Actor_FindById(int);
int Chara_FindIdByName(const char *);
Actor *Actor_FindByExactName(const char *);
int strcmp(const char *, const char *);
extern const char s_player_2[1];
extern const char s_master[1];
extern const char s_servant[1];
extern const char s_tplayer[1];
extern const char s_tmaster[1];
extern const char s_tservant[1];
extern const char s_talkchar[1];

Actor *Actor_FindByName(const char *name)
{
    if (strcmp(s_player_2, name)) {
        if (strcmp(s_master, name)) {
            if (strcmp(s_servant, name)) {
                if (strcmp(s_tplayer, name)) {
                    if (strcmp(s_tmaster, name)) {
                        if (strcmp(s_tservant, name)) {
                            if (strcmp(s_talkchar, name)) {
                                Actor *actor = Actor_FindByExactName(name);
                                if (!actor) {
                                    int id = Chara_FindIdByName(name);
                                    if (id != -1)
                                        return Actor_FindById(id);
                                    return 0;
                                }
                                return actor;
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
}
