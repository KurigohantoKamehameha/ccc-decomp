#include "game/addr.h"
#include "game/sphere_funcs.h"
#include "game/actor_fade.h"
#include "game/actor_flag_groups.h"
#include "game/actor_funcs.h"
#include "game/actor_globals.h"
#include "game/actor_kinds.h"
#include "game/array_funcs.h"
#include "game/chara_funcs.h"
#include "game/chara_globals.h"
#include "game/d_list_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_globals.h"
#include "game/field_obj_list.h"
#include "game/field_scene.h"
#include "game/hidden_request.h"
#include "game/libc_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/player_globals.h"
#include "game/psp_funcs.h"
#include "game/save.h"
#include "game/script.h"
#include "game/script_context_funcs.h"
#include "game/script_funcs.h"
#include "game/shadow_funcs.h"
#include "game/types.h"
#include "game/vec_ops.h"
#include "game/vfpu_funcs.h"

using namespace vec_ops;

extern "C" {
void __record_needed_destruction(int *);
extern Vec3 g_ActorMgrUnusedPos;
extern int g_ActorMgrGlobalDtorNode;
extern int g_CommonModelADtorNode;
extern int g_CommonModelBDtorNode;
}

void ActorMgr_Link(Actor *self)
{
    unsigned int flags = self->flags;
    if (flags & ACTOR_UNLINKED) {
        int group = self->group;
        ActorLink *head;
        ActorLink *node;
        ActorLink *insert;
        self->flags = flags & ~0x20u;
        head = &g_ActorMgr[group].node;
        node = head->next;
        insert = &self->node;
        if (node != head) {
            int order = self->kind;
            do {
                if (order < node->actor->kind) {
                    ActorLink *prev = node->prev;
                    if (prev != head)
                        DList_InsertBefore((DListNode *)&prev->actor->node, (DListNode *)insert);
                    else
                        DList_InsertAfter((DListNode *)head, (DListNode *)insert);
                    return;
                }
                node = node->next;
            } while (node != head);
        }
        DList_InsertBefore((DListNode *)head, (DListNode *)insert);
    }
}

void ActorMgr_Remove(Actor *actor)
{
    ActorMgr_Unlink(actor);
    DList_Remove((DListNode *)&actor->link);
}

void ActorMgr_Unlink(Actor *actor)
{
    if (!(actor->flags & ACTOR_UNLINKED)) {
        DList_Remove((DListNode *)&actor->node);
        actor->flags |= ACTOR_UNLINKED;
    }
}

void ActorMgr_CollideFieldObjs(void)
{
    if (Field_HasFlag(FIELD_NO_OBJECT_COLLISION))
        return;
    for (int i = 0; i < 4; i++) {
        FieldObjNode *node = &g_FieldObjLists[i]->head;
        for (FieldObjNode *next = node->next; next != &g_FieldObjLists[i]->head; next = next->next) {
            FieldObj *fieldObj = next->obj;
            if (fieldObj->flags & FIELD_OBJ_DISABLED)
                continue;
            if (!(fieldObj->flags & 4))
                continue;
            for (int j = 0; j < 4; j++) {
                ActorLink *head = &g_ActorMgr[j].node;
                for (ActorLink *link = head->next; link != head; link = link->next) {
                    Actor *actor = link->actor;
                    if (actor->stateFlags & ACTOR_STATE_DISABLED)
                        continue;
                    if (!(actor->flags & ACTOR_ALWAYS_ACTIVE) && actor->fadeStep == ACTOR_FADE_STEPS)
                        continue;
                    if (actor->flags & ACTOR_IMMOVABLE)
                        continue;
                    Pos3W pos, objPos, dir;
                    float push;
                    Pos3W away;
                    Pos3W *unusedPtr = &away;
                    Actor_GetPos(actor, &pos);
                    objPos = *(Pos3W *)&fieldObj->position;
                    objPos.y = 0.0f;
                    pos.y = 0.0f;
                    if (Sphere_GetOverlap((const Vec3Copy *)&pos, (const Vec3Copy *)&objPos, actor->settings->radius,
                            fieldObj->radius, &push)) {
                        Sub(away, pos, objPos);
                        dir = away;
                        Normalize(away, dir);
                        dir = away;
                        pos += dir * push;
                        pos.y = actor->pos.y;
                        Actor_SetPosVec(actor, &pos);
                    }
                }
            }
        }
    }
}

void ActorMgr_ReleaseActors(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].link;
        ActorLink *next = link->next;
        while (next != link) {
            ActorLink *following = next->next;
            Chara_ReleaseResources(next->actor, 1);
            next = following;
        }
    }
}

void ActorMgr_UpdateReactions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        ActorLink *next = link->next;
        if (next != link) {
            do {
                Actor *actor = next->actor;
                int action = Actor_GetReactionAction(actor);
                if (action == -1)
                    action = Actor_GetForcedAction(actor);
                if (action != -1) {
                    actor->action = action;
                    ScriptContext_SetActor(actor);
                    Actor_ApplyAction(actor);
                    Script_Update(&actor->script, 1);
                    Actor_UpdateSteering(actor);
                }
                next = next->next;
            } while (next != link);
        }
    }
}

void ActorMgr_BeginShadows(void *arg)
{
    Shadow_BeginDraw(arg);
}

void ActorMgr_EndShadows(void *arg)
{
    Shadow_EndDraw(arg);
}

void ActorMgr_DrawBlobShadows(void)
{
    Mat4 matrix;
    Addr saved = (Addr)sceGuGetAllStatus();
    sceGuDisable(9);
    sceGuDisable(5);
    sceGuBlendFunc(0, 2, 3, 0, 0);
    sceGuTexFunc(0, 1);
    sceGuSetStatus(7, 0);
    sceGuEnable(1);
    sceGuAmbient((int *)0xFF9B9B9B);
    sceGuDepthMask(1);
    Vfpu_Mat4Identity(&matrix);
    sceGuSetMatrix(2, &matrix);
    int i;
    for (i = 0; i < 4; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            int draw = 0;
            if (actor->stateFlags & ACTOR_STATE_DISABLED)
                continue;
            if (actor->flags & (ACTOR_CULLED | ACTOR_NO_SHADOW))
                continue;
            if (actor->fadeStep == ACTOR_FADE_STEPS)
                continue;
            if (actor->settings->blobShadow == 1)
                draw = 1;
            else if (Field_HasFlag(FIELD_SHADOWS_ON_TOP))
                draw = 1;
            else if (actor->onGround) {
                if (g_GameState.area == 156 || g_GameState.area == 157)
                    draw = 0;
                else
                    draw = (actor->groundAttr & 0x80000000u) != 0;
            }
            if (draw)
                Actor_DrawBlobShadow(actor, 0, actor->position.y);
        }
    }
    sceGuSetAllStatus((void *)saved);
}

void ActorMgr_ClearEventMotions(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].link;
        ActorLink *link;
        for (link = head->next; link != head; link = link->next) {
            Actor *actor = link->actor;
            if (actor) {
                if (!(actor->assetFlags & ACTOR_ASSET_KEEP_EVENT_MOTION)) {
                    actor->model.motion = 0;
                    actor->model.nextMotion = 0;
                } else
                    actor->assetFlags &= ~ACTOR_ASSET_KEEP_EVENT_MOTION;
            }
        }
    }
}

void ActorMgr_RequestHidden(Actor *actor, int hidden, int othersOnly)
{
    HiddenRequest *request = (HiddenRequest *)Mem_New(sizeof(HiddenRequest));
    request->actor = actor;
    request->hidden = hidden;
    request->othersOnly = othersOnly;
    HiddenRequestLink *node = &request->node;
    DList_Init((DListNode *)node);
    request->node.request = request;
    DList_InsertBefore((DListNode *)&g_HiddenRequests, (DListNode *)node);
}

void ActorMgr_ApplyHiddenRequest(void)
{
    Actor *companion = 0;
    ActorLink *link = (ActorLink *)g_HiddenRequests.next;
    if (link != (ActorLink *)&g_HiddenRequests) {
        HiddenRequest *request = (HiddenRequest *)link->actor;
        if (request->othersOnly == 1) {
            Actor *actor = request->actor;
            if (actor) {
                Actor *other = actor->partner;
                if (other)
                    companion = other;
                else {
                    other = actor->leader;
                    if (other)
                        companion = other;
                }
            }
        }
        for (int i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].node;
            for (link = head->next; link != head; link = link->next) {
                Actor *actor = link->actor;
                if (request->othersOnly == 0 || (actor != request->actor && actor != companion)) {
                    if (!(actor->flags & ACTOR_DEFEATED))
                        actor->nextHidden = request->hidden;
                }
            }
        }
        DList_Remove((DListNode *)&request->node);
        Mem_Free(request);
    }
}

void ActorMgr_ClearHiddenRequests(void)
{
    HiddenRequestLink *link = g_HiddenRequests.next;
    while (link != &g_HiddenRequests) {
        HiddenRequest *request = link->request;
        HiddenRequestLink *next = request->node.next;
        DList_Remove((DListNode *)&request->node);
        Mem_Free(request);
        link = next;
    }
}

void ActorMgr_DeleteStepEffects(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        for (ActorLink *next = link->next; next != link; next = next->next)
            if (next->actor)
                Actor_DeleteStepEffects(next->actor);
    }
}

void ActorMgr_InitGlobal(void)
{
    __vec_new(g_ActorMgr, 4, sizeof(Actor), Actor_Ctor);
    __record_needed_destruction(&g_ActorMgrGlobalDtorNode);
    Model_Ctor(&g_CommonModelA);
    __record_needed_destruction(&g_CommonModelADtorNode);
    Model_Ctor(&g_CommonModelB);
    __record_needed_destruction(&g_CommonModelBDtorNode);
    g_ActorMgrUnusedPos.z = g_ActorMgrUnusedPos.y = g_ActorMgrUnusedPos.x = g_SavedPlayerPos.z = g_SavedPlayerPos.y =
        g_SavedPlayerPos.x = 0.0f;
}

void ActorMgr_DisableLookAt(int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = link->next; node != link; node = node->next) {
            if (on)
                Actor_DisableLookAt(node->actor);
            else
                Actor_EnableLookAt(node->actor);
        }
    }
}

void ActorMgr_ResetLookAt(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        for (ActorLink *next = link->next; next != link; next = next->next)
            if (next->actor)
                Actor_ResetLookAt(next->actor);
    }
}

void ActorMgr_SyncLookAt(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        for (ActorLink *next = link->next; next != link; next = next->next)
            if (next->actor)
                Actor_SyncLookAt(next->actor);
    }
}

void ActorMgr_SetFlags(int group, int field, unsigned int mask)
{
    int i, end;
    if (group == -1) {
        i = 0;
        end = 4;
    } else {
        i = group;
        end = group + 1;
    }
    for (; i < end; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            switch (field) {
            case 0:
                actor->options |= mask;
                break;
            case 1:
                actor->stateFlags |= mask;
                break;
            case 2:
                actor->reactions |= mask;
                break;
            case 3:
                actor->actionFlags |= mask;
                break;
            case 4:
                actor->flags |= mask;
                break;
            }
        }
    }
}

void ActorMgr_ClearFlags(int group, int field, unsigned int mask)
{
    int i, end;
    if (group == -1) {
        i = 0;
        end = 4;
    } else {
        i = group;
        end = group + 1;
    }
    for (; i < end; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            switch (field) {
            case 0:
                actor->options &= ~mask;
                break;
            case 1:
                actor->stateFlags &= ~mask;
                break;
            case 2:
                actor->reactions &= ~mask;
                break;
            case 3:
                actor->actionFlags &= ~mask;
                break;
            case 4:
                actor->flags &= ~mask;
                break;
            }
        }
    }
}

int ActorMgr_Count(int group)
{
    int i, end, count;
    if (group == -1) {
        i = 0;
        end = 4;
    } else {
        i = group;
        end = group + 1;
    }
    count = 0;
    for (; i < end; i++)
        count += DList_Count((DListNode *)&g_ActorMgr[i].node);
    return count;
}

int ActorMgr_CountEnemies(void)
{
    ActorLink *link;
    int count = 0;
    for (link = g_ActorMgr[1].node.next; link != &g_ActorMgr[1].node; link = link->next) {
        Actor *actor = link->actor;
        if (actor->kind == ACTOR_KIND_RIVAL_MASTER)
            continue;
        if (actor->kind == ACTOR_KIND_RIVAL_SERVANT)
            continue;
        if (Actor_IsTargetable(actor, 0))
            count++;
    }
    return count;
}

void ActorMgr_SetNoCollideOthers(Actor *selected, int mode, int enabled)
{
    Actor *other = 0;
    int i;
    if (mode == 1 && selected) {
        if (selected->partner)
            other = selected->partner;
        else if (selected->leader)
            other = selected->leader;
    }
    for (i = 0; i < 4; ++i) {
        ActorLink *head = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = head->next; node != head; node = node->next) {
            Actor *actor = node->actor;
            if (enabled) {
                if (actor != selected && actor != other)
                    actor->stateFlags |= ACTOR_STATE_DISABLED;
            } else {
                actor->stateFlags &= ~ACTOR_STATE_DISABLED;
            }
        }
    }
}

void ActorMgr_SetNoCollideEnemies(int on)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = link->next; node != link; node = node->next) {
            Actor *actor = node->actor;
            if (actor->id >= 0x39 && actor->id < 0x98 && !actor->name[0]) {
                if (on)
                    actor->stateFlags |= ACTOR_STATE_DISABLED;
                else
                    actor->stateFlags &= ~ACTOR_STATE_DISABLED;
            }
        }
    }
}

int ActorMgr_CountByName(const char *name)
{
    int count = 0;
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = link->next; node != link; node = node->next) {
            if (strcmp(node->actor->name, name) == 0)
                count++;
        }
    }
    return count;
}

void ActorMgr_ClearInvisible(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = link->next; node != link; node = node->next)
            Actor_ClearInvisible(node->actor);
    }
}

void ActorMgr_MakeGray(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        for (ActorLink *next = link->next; next != link; next = next->next)
            if (next->actor)
                Actor_MakeGray(next->actor);
    }
}

void ActorMgr_MakeSepia(void)
{
    for (int i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        for (ActorLink *next = link->next; next != link; next = next->next)
            if (next->actor)
                Actor_MakeSepia(next->actor);
    }
}

void ActorMgr_ExpireTimers(void)
{
    int i;
    for (i = 0; i < 4; i++) {
        ActorLink *link = &g_ActorMgr[i].node;
        ActorLink *node;
        for (node = link->next; node != link; node = node->next) {
            Actor *actor = node->actor;
            if ((actor->flags & ACTOR_IN_AUTO_BATTLE) && actor->timer)
                actor->timer = 1;
        }
    }
}

void ActorMgr_DestroyActors(void)
{
    __vec_delete(g_ActorMgr, 4, sizeof(Actor), Actor_Dtor, 0, 0);
}
