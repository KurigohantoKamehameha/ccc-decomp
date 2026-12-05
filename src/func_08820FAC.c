typedef struct { char pad[0x990]; char name[1]; } Actor;
typedef struct Node { Actor *actor; struct Node *next; } Node;
typedef struct { Node head; char gap[0x1C08]; } Group;
typedef struct { char pad[0x91C]; Group groups[4]; } Manager;
extern Manager g_ActorMgr;
extern int strcmp(const char *, const char *);
Actor *func_08820FAC(const char *name)
{
    int i = 0;
    Group *group = g_ActorMgr.groups + i;
    do {
        Node *head = &group->head;
        Node *node = head->next;
        if (node != head) {
            do {
                Actor *actor = node->actor;
                if (strcmp(actor->name, name) == 0)
                    return actor;
                node = node->next;
            } while (node != head);
        }
        ++i;
        ++group;
    } while (i < 4);
    return 0;
}
