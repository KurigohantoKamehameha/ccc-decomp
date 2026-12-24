#include "game/vec.h"
#include "game/event.h"
#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/bg_field_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_pack_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/event_funcs.h"
#include "game/event_res_funcs.h"
#include "game/field_funcs.h"
#include "game/var_funcs.h"
#include "game/event_globals.h"
#include "game/story_vars.h"

void Event_ReloadServantEx(Event *o, int kind)
{
    Actor *a = Actor_FindByName(D_089BD878);
    if (a) {
        Vec3WA pos, rot;
        int f18 = a->group;
        int k = a->kind;
        int id = a->id;
        int f24 = a->linkId;
        int n = Actor_GetModelVariant(a);
        int n2 = CharaParam_FindIndex(id);
        int m = Chara_GetLevel(a);
        int f20 = a->assetFlags;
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
        switch (k) {
        case 1:
            w = ((char *)&g_Save.servantParam);
            Var_Set(VAR_SERVANT_COSTUME, kind);
            x = 1;
        }
        if (BgField_IsCurrentServantName()) {
            Field_ReleaseMapResources();
            Field_ReleaseSubMapPak();
            Field_RequestSubMapPak(BgField_GetId(), -1, kind);
        }
        if (f20 & 2) {
            EventRes_ReleaseServantExPak(o->res);
            CharaPack_ResetBySecondaryId(id);
            CharaPack_Spawn(f18, k, id, x, f24, n2, 1, (int)w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 1);
        } else {
            CharaPack_ReleaseByCharaId(id);
            CharaPack_Spawn(f18, k, id, x, f24, n2, 1, (int)w, m, 0, kind, n, -1, 0, 0, 0, 0, 0, 0);
        }
        CharaPack_SetPosition(k, (const CharaPackVector *)&pos);
        CharaPack_SetRotation(k, (const CharaPackVector *)&rot);
        for (int i = 0; i < 60; i++) {
            int id = i + 25;
            if (EventRes_HasPakId(o->res, id)) {
                EventRes_ReleaseById(o->res, id, 0);
                EventRes_ReleasePakById(o->res, id);
                int s = EventRes_GetServantPakGroup(o->res, id);
                if (EventRes_GetServantPakIndex(o->res, id) == kind)
                    Event_RequestCharaPak(o, s, 0, kind, 0);
            }
        }
        o->state = 2;
    }
}
