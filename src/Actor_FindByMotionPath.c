#include "game/actor.h"

typedef struct MotionPath {
    char root[4];
    char name[252];
} MotionPath;

void *memset(void *, int, unsigned int);
int strlen(const char *);
void Path_StripExt(const char *, char *);
void Path_GetDir(char *, char *);
void Actor_FindByName(const char *);

void Actor_FindByMotionPath(const char *path)
{
    MotionPath parts;
    memset(&parts, 0, 255);
    Path_StripExt(path, (char *)&parts);
    Path_GetDir((char *)&parts, (char *)&parts);
    parts.name[strlen(parts.name) - 5] = '\0';
    Actor_FindByName(parts.name);
}
