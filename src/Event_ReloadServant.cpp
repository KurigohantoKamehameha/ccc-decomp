#include "game/vec.h"
#include "game/event.h"
#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/var_funcs.h"
#include "game/event_globals.h"
#include "game/story_vars.h"

void Event_ReloadServant(Event *o, int kind)
{
    int who = kind;
    int old = g_Save.chosenServantCostume;
    Actor *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->group;
        int k = a->kind;
        int id = a->id;
        int f24 = a->linkId;
        int n84 = Actor_GetModelVariant(a);
        int n80 = CharaParam_FindIndex(id);
        int m = Chara_GetLevel(a);
        Vec3WA *p = Actor_BackupPos(a);
        if (p)
            pos = *p;
        Vec3WA *q = (Vec3WA *)Actor_GetRotation(a);
        if (q)
            rot = *q;
        int x = -1;
        char *w = 0;
        Chara_ReleaseResources(a, 1);
        int r = (int)CharaData_Find(id);
        if (r)
            CharaData_Free((CharacterData *)r);
        if (k == 1) {
            w = ((char *)&g_Save.servantParam);
            Var_Set(VAR_SERVANT_COSTUME, who);
            x = 1;
        }
        CharaPack_ReleaseByCharaId(id);
        CharaPack_Spawn(f18, k, id, x, f24, n80, 1, (int)w, m, 0, who, n84, -1, 0, 0, 1, 1, 1, 1);
        a = Actor_FindByName(D_089BD878);
        if (a) {
            Actor_SetPosVec(a, &pos);
            Actor_SetRotationVec(a, &rot);
            if (kind != old) {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->res, id) && EventRes_GetServantPakIndex(o->res, id) != who) {
                        EventRes_ReleaseById(o->res, id, 0);
                        EventRes_ReleasePakById(o->res, id);
                    }
                }
                Event_LoadFiles2(o->res);
            } else {
                for (int i = 0; i < 60; i++) {
                    int id = i + 25;
                    if (EventRes_HasPakId(o->res, id) && EventRes_GetServantPakIndex(o->res, id) == who) {
                        EventRes_ReleaseById(o->res, id, 0);
                        Event_LoadFilesById(o->res, id);
                    }
                }
            }
        }
    }
}
