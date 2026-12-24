#include "game/rng.h"
#include "game/title_funcs.h"
#include "game/file_buf_funcs.h"
#include "game/file_ref_funcs.h"
#include "game/task_funcs.h"

typedef struct State {
    char pad[0x44];
    const void *type;
    int field48, field4C, field50, field54, time, field5C, field60, field64;
    char buffer[12];
    int fields[6];
    int pad8C, field90, field94, field98, field9C, fieldA0, fieldA4, fieldA8, fieldAC;
} State;

extern "C" const char Title_vtable[1];
extern "C" void *g_TitleText;
extern "C" unsigned int g_TitleTextSize;

namespace {

}

State *Title_Ctor(State *state)
{
    Task_Ctor((Task *)state, 0);
    state->type = Title_vtable;
    void *buffer = state->buffer;
    FileBuf_Ctor((FileRef *)buffer);
    state->field60 = 0;
    state->field64 = 0;
    state->field48 = 0;
    state->field4C = 0;
    state->field50 = 0;
    state->field90 = 1;
    state->fieldA0 = 0;
    state->fieldA4 = 0;
    state->field94 = 0;
    state->field98 = 0;
    state->field9C = 0;
    state->field54 = 0;
    state->fieldA8 = 0;
    state->field5C = 0;

    Rng random;
    int roll = random.Next() % 150;
    state->fieldAC = 0;
    state->time = roll + 250;

    for (unsigned int index = 0; index < 6; ++index) {
        state->fields[index] = 0;
    }
    FileRef_Set((PopupDialog *)buffer, (int)g_TitleText, g_TitleTextSize);
    return state;
}
