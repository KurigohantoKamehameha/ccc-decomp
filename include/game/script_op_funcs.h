#ifndef GAME_SCRIPT_OP_FUNCS_H
#define GAME_SCRIPT_OP_FUNCS_H

typedef struct RenderTask RenderTask;
typedef struct Script Script;
typedef struct ScriptView ScriptView;

#ifdef __cplusplus
extern "C" {
#endif
int *ScriptOp_VarMath(Script *script);
int *ScriptOp_GameFlow(Script *script);
int *ScriptOp_SaveDialog(Script *script);
int *ScriptOp_Collision(Script *script);
int *ScriptOp_Model(Script *script);
int *ScriptOp_Pad(Script *script);
int *ScriptOp_NoOp(Script *script);
int *ScriptOp_BattleUnit(Script *script);
int *ScriptOp_ActorAi(Script *script);
int *ScriptOp_AreaShape(Script *script);
int *ScriptOp_Inventory(Script *script);
int *ScriptOp_Effect(Script *script);
int *ScriptOp_RenderPos(Script *script);
int *ScriptOp_RenderScale(Script *script);
int *ScriptOp_RenderRot(Script *script);
int *ScriptOp_RenderWave(Script *script);
int *ScriptOp_FieldStatus(Script *script);
int *ScriptOp_33(Script *script);
int *ScriptOp_Battle(Script *script);
int *ScriptOp_Chara(Script *script);
int *ScriptOp_Compare(Script *script);
int *ScriptOp_Control(ScriptView *script);
int *ScriptOp_Event(Script *script);
int *ScriptOp_ExtData(Script *script);
int *ScriptOp_Field(Script *script);
int *ScriptOp_FieldObj(Script *script);
void ScriptOp_FieldObjStub(void *arg0);
int *ScriptOp_FieldScene(Script *script);
int ScriptOp_FieldSceneStub(int *arg0, int arg1, int arg2);
int *ScriptOp_Flow(Script *script);
int *ScriptOp_Game(Script *script);
int *ScriptOp_Memory(Script *script);
int *ScriptOp_MobCtrl(Script *script);
int *ScriptOp_Money(Script *script);
int *ScriptOp_Motion(Script *script);
void ScriptOp_Motion59Stub(char *arg0, char *arg1);
int ScriptOp_Motion60Stub(char *arg0);
void ScriptOp_Motion61Stub(Script *script, RenderTask *renderTask, int arg2, int arg3, int arg4);
void ScriptOp_Motion62Stub(Script *script, char *arg1, int arg2, int arg3);
void ScriptOp_Motion67Stub(Script *script, RenderTask *renderTask);
int *ScriptOp_Pak(Script *script);
int *ScriptOp_Params(Script *script);
void ScriptOp_PlayMotionOf(Script *script, int loop, int keepFade, int hasTarget);
int *ScriptOp_Proc(Script *script);
int *ScriptOp_RenderAnim(Script *script);
int *ScriptOp_RenderTask(Script *script);
int ScriptOp_RenderTaskStub2(int *pc, int arg);
int ScriptOp_RenderTaskStub5(int arg, int *pc, int arg2);
int *ScriptOp_Save(Script *script);
int *ScriptOp_Sound(Script *script);
int *ScriptOp_Vars(Script *script);
#ifdef __cplusplus
}
#endif

#endif
