typedef struct {
    char pad[0x14];
    int id;
    char gap[0x978];
    char name[1];
} Actor;
typedef struct Node {
    Actor *actor;
    struct Node *next;
} Node;
typedef struct {
    Node head;
    char gap[0x1C08];
} Group;
typedef struct {
    char pad[0x910];
    Group groups[4];
} Manager;
extern Manager g_ActorMgr;
extern int strcmp(const char *, const char *);
extern int func_08820D2C(const char *);
extern int func_0882171C(Actor *, void *);
Actor *func_08821B30(const char *name)
{
    int id = func_08820D2C(name);
    int i = 0;
    Group *group = g_ActorMgr.groups + i;
    do {
        Node *head = &group->head;
        Node *node = head->next;
        if (node != head) {
            do {
                Actor *actor = node->actor;
                if ((strcmp(actor->name, name) == 0 || id == actor->id) && func_0882171C(actor, 0))
                    return actor;
                node = node->next;
            } while (node != head);
        }
        ++i;
        ++group;
    } while (i < 4);
    return 0;
}
