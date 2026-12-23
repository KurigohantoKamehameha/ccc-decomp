typedef unsigned int size_t;
size_t strlen(const char *);
void *memset(void *, int, size_t);
typedef struct E { char name[0x80]; int id; } E;
typedef struct O { char pad[0x17E8]; E e[15]; } O;
int EventRes_AddMotion(O *, char *, int);
void EventRes_LoadPendingMotions(O *o)
{
    int i;
    for (i = 0; i < 15; i++) {
        if (strlen(o->e[i].name)) {
            if (EventRes_AddMotion(o, o->e[i].name, o->e[i].id)) {
                memset(o->e[i].name, 0, 0x80);
                o->e[i].id = -1;
            }
        }
    }
}
