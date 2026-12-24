struct EventRes;
extern "C" {
struct E {
    void *data;
    int id;
    int pad8;
};

struct O {
    char p[0x25A4];
    struct E e[15];
    char q[0x2CE0 - 0x25A4 - 15 * 12];
    int n;
};

void *File_Load(char *, int, int, int, int, void *);
void EffectSystem_AddPack(void *, int, void *);

void EventRes_AddEffectFile(EventRes *eventRes, char *name, int x)
{
    int i;
    if (((O *)eventRes)->n < 15) {
        for (i = 0; i < 15; i++) {
            if (((O *)eventRes)->e[i].data)
                continue;
            ((O *)eventRes)->e[i].id = x;
            ((O *)eventRes)->e[i].data = File_Load(name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack(((O *)eventRes)->e[i].data, 1, 0);
            ((O *)eventRes)->n++;
            break;
        }
    }
}
}
