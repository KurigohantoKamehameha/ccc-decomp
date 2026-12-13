typedef struct {
    char pad[0x44];
    const void *type;
    int field48, field4C, field50, field54, time, field5C, field60, field64;
    char buffer[12];
    int fields[6];
    int pad8C, field90, field94, field98, field9C, fieldA0, fieldA4, fieldA8, fieldAC;
} State;

extern "C" const char D_08A2CB78[1];
extern "C" void *D_08A29200;
extern "C" unsigned int D_08A29204;
extern "C" int rand(void);
extern "C" void List_Init(void *, void *);
extern "C" void func_08805588(void *);
extern "C" void func_0880562C(void *, void *, unsigned int);

namespace {

struct Rng {
    unsigned int state;
    Rng() : state(rand()) {}
    unsigned short Next()
    {
        state = state * 0x343FDu + 0x269EC3u;
        return (state >> 16) & 0x7FFF;
    }
};

}

extern "C" State *func_088B4C24(State *state)
{
    List_Init(state, 0);
    state->type = D_08A2CB78;
    void *buffer = state->buffer;
    func_08805588(buffer);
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
    func_0880562C(buffer, D_08A29200, D_08A29204);
    return state;
}
