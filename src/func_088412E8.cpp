struct Data {
    char bytes[16];

    Data();
    static void *operator new(unsigned int size) throw();
};

struct State {
    char pad[0x10];
    Data *data;
};

extern "C" void *Mem_New(unsigned int size);
extern "C" void func_0883DAE8(Data *data);
extern "C" int func_0883DB38(Data *data, int first, float speed);
extern "C" int func_0883DBAC(Data *data, int second);
extern "C" void func_08841408(State *state);

inline void *Data::operator new(unsigned int size) throw()
{
    return Mem_New(size);
}

inline Data::Data()
{
    func_0883DAE8(this);
}

extern "C" int func_088412E8(State *state, int first, int second, float speed)
{
    if (!(first | second)) {
        return 0;
    }

    Data *data = new Data;
    state->data = data;
    if (!data) {
        return 0;
    }
    if (!func_0883DB38(data, first, speed)) {
        func_08841408(state);
        return 0;
    }
    if (second && !func_0883DBAC(state->data, second)) {
        func_08841408(state);
        return 0;
    }
    return 1;
}
