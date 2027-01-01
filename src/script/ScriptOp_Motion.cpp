#include "game/addr.h"
#include "game/dialog_box_funcs.h"
#include "game/message_speed_funcs.h"
#include "game/render_task.h"
#include "game/render_task_funcs.h"
#include "game/screen_filter_funcs.h"
#include "game/script_funcs.h"
#include "game/script_task.h"
#include "game/script_op_funcs.h"
#include "game/text_funcs.h"
#include "game/text_scroll.h"
#include "game/text_task_funcs.h"
#include "game/force_inline.h"
#ifdef CCC_PORT
#include "reading.h"
#include "text_lines.h"
#define TASK_TEXT(task) ((char *)TextLines_Get(&(task)))
#define TASK_WRAP(scroll) TextLines_GetWrap((scroll)->wrap)
#else
#define TASK_TEXT(task) ((char *)(task).data)
#define TASK_WRAP(scroll) (scroll)->wrap
#endif

FORCE_INLINE void SetResult(Script *script, int value)
{
    script->res = value;
    script->res2 = value;
}

FORCE_INLINE char *CodeAddress(Script *script, int word)
{
    int offset = script->pc[word];
    return script->base + offset;
}

FORCE_INLINE void SetTaskType(Script *script, int &type)
{
    int i = Script_Arg(script, script->pc[1]);
    type = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].type = type;
    script->pc += 3;
}

FORCE_INLINE void SetTaskTypeAndData(Script *script, int &type)
{
    int i = Script_Arg(script, script->pc[1]);
    type = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].type = type;
    script->owner->tasks[i].data = CodeAddress(script, 3);
    script->pc += 4;
}

FORCE_INLINE void SetTaskTypeAndParam(Script *script, int &type, int &param)
{
    int i = Script_Arg(script, script->pc[1]);
    type = Script_Arg(script, script->pc[2]);
    param = Script_Arg(script, script->pc[3]);
    script->owner->tasks[i].type = type;
    script->owner->tasks[i].param = (void *)AS_POINTER(param);
    script->pc += 4;
}

FORCE_INLINE void SetTaskTypeAndParams(Script *script, int &type, int &param)
{
    int i = Script_Arg(script, script->pc[1]);
    type = Script_Arg(script, script->pc[2]);
    param = Script_Arg(script, script->pc[3]);
    int param2 = Script_Arg(script, script->pc[4]);
    script->owner->tasks[i].type = type;
    script->owner->tasks[i].param = (void *)AS_POINTER(param);
    script->owner->tasks[i].param2 = param2;
    script->pc += 5;
}

FORCE_INLINE void SetTaskParam(Script *script, int &param)
{
    int i = Script_Arg(script, script->pc[1]);
    param = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].param = (void *)AS_POINTER(param);
    script->pc += 3;
}

FORCE_INLINE void SetTaskParam2(Script *script, int &param2)
{
    int i = Script_Arg(script, script->pc[1]);
    param2 = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].param2 = param2;
    script->pc += 3;
}

FORCE_INLINE void SetTaskParam3(Script *script, int &param3)
{
    int i = Script_Arg(script, script->pc[1]);
    param3 = Script_Arg(script, script->pc[2]);
    script->owner->tasks[i].param3 = param3;
    script->pc += 3;
}

FORCE_INLINE void SetTaskParamAddress(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    script->owner->tasks[i].param = (void *)CodeAddress(script, 2);
    script->pc += 3;
}

FORCE_INLINE void SetTaskParam2Address(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    script->owner->tasks[i].param2 = (Addr)CodeAddress(script, 2);
    script->pc += 3;
}

FORCE_INLINE void SetTaskParam3Address(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    script->owner->tasks[i].param3 = (Addr)CodeAddress(script, 2);
    script->pc += 3;
}

FORCE_INLINE void SetTaskData(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    script->owner->tasks[i].data = CodeAddress(script, 2);
    script->pc += 3;
}

FORCE_INLINE void SetTaskDataFromOperand(Script *script, int *&offset)
{
    script->pc = Script_ReadOpOperand(script, script->pc, &offset);
    int i = Script_Arg(script, *script->pc);
    int off = *offset;
    script->owner->tasks[i].data = script->base + off;
    script->pc += 1;
}

FORCE_INLINE void ClearTaskData(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    script->owner->tasks[i].data = 0;
    script->pc += 2;
}

FORCE_INLINE void RestartText(Script *script, int i, int &count)
{
    TextScroll *scroll = (TextScroll *)script->owner->tasks[i].param;
    count = 0;
    scroll->position = 0;
#ifdef CCC_PORT
    Reading_StartText((char *)script->owner->tasks[i].data);
#endif
    Text_Parse(TASK_TEXT(script->owner->tasks[i]), scroll->width, scroll->height, TASK_WRAP(scroll), -1, 0, &count, 0,
        0, 0, 10);
    SetResult(script, count);
}

FORCE_INLINE void StartText(Script *script, int &count)
{
    int i = Script_Arg(script, script->pc[1]);
    script->owner->tasks[i].type = RENDER_TASK_DIALOG_TEXT;
    script->owner->tasks[i].data = CodeAddress(script, 2);
    script->owner->tasks[i].param = (void *)CodeAddress(script, 3);
    RestartText(script, i, count);
    script->pc += 4;
}

FORCE_INLINE void GetTextPosition(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    SetResult(script, TextTask_GetPos(&script->owner->tasks[i]));
    script->pc += 2;
}

FORCE_INLINE void SetTextFadeSpan(Script *script, int &span)
{
    int i = Script_Arg(script, script->pc[1]);
    span = Script_Arg(script, script->pc[2]);
    TextTask_SetFadeSpan(&script->owner->tasks[i], span);
    script->pc += 3;
}

FORCE_INLINE void SetTextCharDelay(Script *script, int &delay)
{
    int i = Script_Arg(script, script->pc[1]);
    delay = Script_Arg(script, script->pc[2]);
    TextTask_SetCharDelay(&script->owner->tasks[i], delay);
    script->pc += 3;
}

FORCE_INLINE void SetTextPosition(Script *script, int &position)
{
    int i = Script_Arg(script, script->pc[1]);
    position = Script_Arg(script, script->pc[2]);
    TextTask_SetPos(&script->owner->tasks[i], position);
    script->pc += 3;
}

FORCE_INLINE void SetTextWrap(Script *script, int &wrap)
{
    int i = Script_Arg(script, script->pc[1]);
    wrap = Script_Arg(script, script->pc[2]);
    TextTask_SetWrap(&script->owner->tasks[i], wrap);
    script->pc += 3;
}

FORCE_INLINE void SetTextScroll(Script *script, int &count)
{
    int i = Script_Arg(script, script->pc[1]);
    script->owner->tasks[i].param = (void *)CodeAddress(script, 2);
    RestartText(script, i, count);
    script->pc += 3;
}

FORCE_INLINE void CountTextLines(Script *script, int &wrap, int &count)
{
    wrap = Script_Arg(script, script->pc[2]);
    count = 0;
    Text_Parse(CodeAddress(script, 1), 14, 14, wrap, -1, 0, &count, 0, 0, 0, 10);
    SetResult(script, count);
    script->pc += 3;
}

FORCE_INLINE void SetTextAlign(Script *script, int &align)
{
    int i = Script_Arg(script, script->pc[1]);
    align = Script_Arg(script, script->pc[2]);
    TextTask_SetAlign(&script->owner->tasks[i], align);
    script->pc += 3;
}

FORCE_INLINE void RunMotion59(Script *script)
{
    int offset = script->pc[1];
    ScriptOp_Motion59Stub(script->base + offset, script->base + script->pc[2]);
    script->pc += 3;
}

FORCE_INLINE void RunMotion60(Script *script)
{
    SetResult(script, ScriptOp_Motion60Stub(CodeAddress(script, 1)));
    script->pc += 2;
}

FORCE_INLINE void RunMotion61(Script *script, int &x, int &y)
{
    int i = Script_Arg(script, script->pc[1]);
    x = Script_Arg(script, script->pc[2]);
    y = Script_Arg(script, script->pc[3]);
    int v = Script_Arg(script, script->pc[4]);
    ScriptOp_Motion61Stub(script, &script->owner->tasks[i], x, y, v);
    script->pc += 5;
}

FORCE_INLINE void RunMotion62(Script *script, int &x, int &y)
{
    int i = Script_Arg(script, script->pc[1]);
    x = Script_Arg(script, script->pc[2]);
    y = Script_Arg(script, script->pc[3]);
    ScriptOp_Motion62Stub(script, (char *)script->owner->tasks[i].data, x, y);
    script->pc += 4;
}

FORCE_INLINE void GetTaskMobId(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    SetResult(script, RenderTask_GetMobId(&script->owner->tasks[i]));
    script->pc += 2;
}

FORCE_INLINE void GetTextEnd(Script *script, int &xVar, int &yVar, float &endX, float &endY)
{
    int i = Script_Arg(script, script->pc[1]);
    xVar = Script_VarIndex(script, script->pc[2]);
    yVar = Script_VarIndex(script, script->pc[3]);
    // Despite its name this draws nothing, it only finds the end of the text.
    DialogBox_FindTextEnd(script, (Item *)&script->owner->tasks[i], &endX, &endY);
    script->owner->vars[xVar] = (int)endX;
    script->owner->vars[yVar] = (int)endY;
    script->pc += 4;
}

FORCE_INLINE void SetTextSize(Script *script, int &width, int &height)
{
    int i = Script_Arg(script, script->pc[1]);
    width = Script_Arg(script, script->pc[2]);
    height = Script_Arg(script, script->pc[3]);
    TextTask_SetSize(&script->owner->tasks[i], width, height);
    script->pc += 4;
}

FORCE_INLINE void SetScreenFilter(Script *script)
{
    ScreenFilter_Set((Addr)CodeAddress(script, 1));
    script->pc += 2;
}

FORCE_INLINE void RunMotion67(Script *script)
{
    int i = Script_Arg(script, script->pc[1]);
    ScriptOp_Motion67Stub(script, &script->owner->tasks[i]);
    script->pc += 2;
}

FORCE_INLINE void UseMessageFadeSpan(Script *script, int &span, int &delay)
{
    int i = Script_Arg(script, script->pc[1]);
    MessageSpeed_GetRates(&span, &delay);
    TextTask_SetFadeSpan(&script->owner->tasks[i], span);
    script->pc += 2;
}

FORCE_INLINE void UseMessageCharDelay(Script *script, int &span, int &delay)
{
    int i = Script_Arg(script, script->pc[1]);
    MessageSpeed_GetRates(&span, &delay);
    TextTask_SetCharDelay(&script->owner->tasks[i], delay);
    script->pc += 2;
}

FORCE_INLINE void GetWiderTextWidth(Script *script, int &other, int &width, int &otherWidth)
{
    int i = Script_Arg(script, script->pc[1]);
    RenderTask *task;
    TextScroll *scroll, *otherScroll;
    int *next;
    other = Script_Arg(script, script->pc[2]);
    RenderTask *tasks = script->owner->tasks;
    task = &tasks[i];
    scroll = (TextScroll *)task->param;
    otherScroll = (TextScroll *)tasks[other].param;
    if (scroll && otherScroll) {
        Text_Parse(TASK_TEXT(*task), scroll->width, scroll->height, TASK_WRAP(scroll), -1, &width, 0, 0, 0, 0, 10);
        Text_Parse(TASK_TEXT(script->owner->tasks[other]), otherScroll->width, otherScroll->height,
            TASK_WRAP(otherScroll), -1, &otherWidth, 0, 0, 0, 0, 10);
        int isWider = otherWidth < width;
        next = script->pc + 3;
        script->res2 = isWider ? (script->res = width) : (script->res = otherWidth);
    } else {
        SetResult(script, 0);
        next = script->pc + 3;
    }
    script->pc = next;
}

FORCE_INLINE void SetDialogOutline(Script *script)
{
    int on = Script_Arg(script, script->pc[1]);
    DialogBox_SetOutline(on);
    script->pc += 2;
}

int *ScriptOp_Motion(Script *script)
{
    int x;
    int y;
    int *a;
    switch ((script->pc[0] >> 8) & 0xFF) {
    case 0:
        SetTaskType(script, x);
        break;
    case 1:
        SetTaskTypeAndData(script, x);
        break;
    case 2:
        SetTaskTypeAndParam(script, x, y);
        break;
    case 3:
        SetTaskTypeAndParams(script, x, y);
        break;
    case 4:
        SetTaskParam(script, x);
        break;
    case 5:
        SetTaskParam2(script, x);
        break;
    case 6:
        SetTaskParam3(script, x);
        break;
    case 7:
        SetTaskParamAddress(script);
        break;
    case 8:
        SetTaskParam2Address(script);
        break;
    case 9:
        SetTaskParam3Address(script);
        break;
    case 10:
        SetTaskData(script);
        break;
    case 11:
        SetTaskDataFromOperand(script, a);
        break;
    case 12:
        ClearTaskData(script);
        break;
    case 50: {
        int count;
        StartText(script, count);
        break;
    }
    case 51:
        GetTextPosition(script);
        break;
    case 52:
        SetTextFadeSpan(script, x);
        break;
    case 53:
        SetTextCharDelay(script, x);
        break;
    case 54:
        SetTextPosition(script, x);
        break;
    case 55:
        SetTextWrap(script, x);
        break;
    case 56: {
        int count;
        SetTextScroll(script, count);
        break;
    }
    case 57: {
        int count;
        CountTextLines(script, x, count);
        break;
    }
    case 58:
        SetTextAlign(script, x);
        break;
    case 59:
        RunMotion59(script);
        break;
    case 60:
        RunMotion60(script);
        break;
    case 61:
        RunMotion61(script, x, y);
        break;
    case 62:
        RunMotion62(script, x, y);
        break;
    case 63:
        GetTaskMobId(script);
        break;
    case 64: {
        float endX;
        float endY;
        GetTextEnd(script, x, y, endX, endY);
        break;
    }
    case 65:
        SetTextSize(script, x, y);
        break;
    case 66:
        SetScreenFilter(script);
        break;
    case 67:
        RunMotion67(script);
        break;
    case 68:
        UseMessageFadeSpan(script, x, y);
        break;
    case 69:
        UseMessageCharDelay(script, x, y);
        break;
    case 70: {
        int width;
        int otherWidth;
        GetWiderTextWidth(script, x, width, otherWidth);
        break;
    }
    case 71:
        SetDialogOutline(script);
        break;
    }
    return script->pc;
}
