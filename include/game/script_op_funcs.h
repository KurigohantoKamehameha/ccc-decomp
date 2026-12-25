#ifndef GAME_SCRIPT_OP_FUNCS_H
#define GAME_SCRIPT_OP_FUNCS_H

typedef struct RenderTask RenderTask;
typedef struct Script Script;
typedef struct ScriptView ScriptView;

#ifdef __cplusplus
extern "C" {
#endif
int *ScriptOp_VarMath(Script *s);
int *ScriptOp_GameFlow(Script *s);
int *ScriptOp_SaveDialog(Script *s);
int *ScriptOp_Collision(Script *s);
int *ScriptOp_Model(Script *s);
int *ScriptOp_Pad(Script *s);
int *ScriptOp_NoOp(Script *s);
int *ScriptOp_BattleUnit(Script *s);
int *ScriptOp_ActorAi(Script *s);
int *ScriptOp_AreaShape(Script *s);
int *ScriptOp_Inventory(Script *s);
int *ScriptOp_Effect(Script *s);
int *ScriptOp_RenderPos(Script *s);
int *ScriptOp_RenderScale(Script *s);
int *ScriptOp_RenderRot(Script *s);
int *ScriptOp_RenderWave(Script *s);
int *ScriptOp_FieldStatus(Script *s);
int *ScriptOp_33(Script *s);
int *ScriptOp_Battle(Script *s);
int *ScriptOp_Chara(Script *s);
int *ScriptOp_Compare(Script *s);
int *ScriptOp_Control(ScriptView *s);
int *ScriptOp_Event(Script *s);
int *ScriptOp_ExtData(Script *s);
int *ScriptOp_Field(Script *s);
int *ScriptOp_FieldObj(Script *s);
void ScriptOp_FieldObjStub(void *arg0);
int *ScriptOp_FieldScene(Script *s);
int ScriptOp_FieldSceneStub(int *arg0, int arg1, int arg2);
int *ScriptOp_Flow(Script *s);
int *ScriptOp_Game(Script *s);
int *ScriptOp_Memory(Script *s);
int *ScriptOp_MobCtrl(Script *s);
int *ScriptOp_Money(Script *s);
int *ScriptOp_Motion(Script *s);
void ScriptOp_Motion59Stub(char *arg0, char *arg1);
int ScriptOp_Motion60Stub(char *arg0);
void ScriptOp_Motion61Stub(Script *script, RenderTask *renderTask, int arg2, int arg3, int arg4);
void ScriptOp_Motion62Stub(Script *script, char *arg1, int arg2, int arg3);
void ScriptOp_Motion67Stub(Script *script, RenderTask *renderTask);
int *ScriptOp_Pak(Script *s);
int *ScriptOp_Params(Script *s);
void ScriptOp_PlayMotionOf(Script *s, int on, int keep, int two);
int *ScriptOp_Proc(Script *s);
int *ScriptOp_RenderAnim(Script *s);
int *ScriptOp_RenderTask(Script *s);
int ScriptOp_RenderTaskStub2(int *pc, int arg);
int ScriptOp_RenderTaskStub5(int arg, int *pc, int arg2);
int *ScriptOp_Save(Script *s);
int *ScriptOp_Sound(Script *s);
int *ScriptOp_Vars(Script *s);
#ifdef __cplusplus
}
#endif

#endif
