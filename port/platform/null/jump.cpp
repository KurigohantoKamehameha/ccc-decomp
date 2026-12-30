#include "jump.h"

#include "../platform.h"

#include "game/actor.h"
#include "game/actor_funcs.h"
#include "game/actor_kinds.h"
#include "game/chara_id_funcs.h"
#include "game/field_funcs.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static const char *s_Areas = "";
static const char *s_Battles = "";

void Jump_ReadArguments(int argc, char **argv)
{
    int i;
    for (i = 1; i + 1 < argc; i++) {
        if (!strcmp(argv[i], "--area"))
            s_Areas = argv[i + 1];
        else if (!strcmp(argv[i], "--battle"))
            s_Battles = argv[i + 1];
    }
}

static Actor *FindEnemy(void)
{
    Actor *actor;
    for (int i = 0; (actor = Actor_GetAt(i)) != 0; i++) {
        if (CharaId_IsEnemy(actor->id))
            return actor;
    }
    return 0;
}

static const char *Next(const char *at)
{
    at = strchr(at, ',');
    return at ? at + 1 : 0;
}

void Jump_Update(int frame)
{
    char text[80];
    const char *at;
    for (at = s_Areas; at && *at; at = Next(at)) {
        int when, area, entry = 0;
        if (sscanf(at, "%d:%d:%d", &when, &area, &entry) < 2 || when != frame)
            continue;
        snprintf(text, sizeof(text), "test: area %d, entry %d%s", area, entry, Field_Get() ? "" : ", but no field is open");
        Platform_Log(text);
        Field_RequestArea(area, entry);
        Field_ChangeArea(area);
    }
    for (at = s_Battles; at && *at; at = Next(at)) {
        if (atoi(at) != frame)
            continue;
        Actor *player = Actor_FindByKind(ACTOR_KIND_PLAYER);
        Actor *enemy = FindEnemy();
        Platform_Log(player && enemy ? "test: battle" : "test: nobody to fight");
        if (player && enemy)
            Field_StartBattle((int)player, (int)enemy, 0, 0, 0.0f);
    }
}
