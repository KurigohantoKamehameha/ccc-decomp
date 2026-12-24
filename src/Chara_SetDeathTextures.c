#include "game/actor.h"

typedef struct {
    char data[24];
} Texture;



extern char s_death_arm_02d[1], s_death_body_02d[1], s_death_face_02d[1], s_death_leg_02d[1];
extern char s_death_arm[1], s_death_body[1], s_death_face[1], s_death_leg[1];
extern char s_heart_02d[1], s_heart[1];
extern int sprintf(char *, const char *, ...);
extern char *strstr(const char *, const char *);
extern const char *PackFile_GetName(void *, int);
extern void Model_ReplaceTexture(void *, const char *, Texture *);

void Chara_SetDeathTextures(Actor *set, int index)
{
    char name[256];
    int part, i;
    if (!set) return;
    switch (set->flags) {
    case 2:
        for (part = 0; part < 4; ++part) {
            switch (part) {
            case 0: sprintf(name, s_death_arm_02d, index + 1); break;
            case 1: sprintf(name, s_death_body_02d, index + 1); break;
            case 2: sprintf(name, s_death_face_02d, index + 1); break;
            case 3: sprintf(name, s_death_leg_02d, index + 1); break;
            }
            for (i = 0; i < set->f8; ++i) {
                if (strstr(PackFile_GetName(set->f10, i), name)) {
                    switch (part) {
                    case 0: Model_ReplaceTexture(set->f0, s_death_arm, &((Texture *)set->kind)[i]); break;
                    case 1: Model_ReplaceTexture(set->f0, s_death_body, &((Texture *)set->kind)[i]); break;
                    case 2: Model_ReplaceTexture(set->f0, s_death_face, &((Texture *)set->kind)[i]); break;
                    case 3: Model_ReplaceTexture(set->f0, s_death_leg, &((Texture *)set->kind)[i]); break;
                    }
                    break;
                }
            }
        }
        break;
    case 3:
        sprintf(name, s_heart_02d, index + 1);
        for (i = 0; i < set->f8; ++i) {
            if (strstr(PackFile_GetName(set->f10, i), name)) {
                Model_ReplaceTexture(set->f0, s_heart, &((Texture *)set->kind)[i]);
                break;
            }
        }
        break;
    }
}
