extern "C" {
typedef struct Pair { unsigned char a, b; } Pair;
typedef struct Ref { int id; int f4; } Ref;
typedef struct Node { char pad00[0x10]; struct Node *parent; Pair pairs[10]; Ref refs[2]; } Node;
void func_0890F6DC(Node *n, int id, bool on)
{
    if (n->parent) {
        if (!on) {
            for (int i = 0; i < 2; i++) {
                on |= n->refs[i].id == id;
                if (on) break;
            }
            for (int i = 0; i < 8; i++) {
                on |= n->pairs[i].b;
                if (on) break;
            }
        }
        n->parent->pairs[id].b = on & 0xFF;
        func_0890F6DC(n->parent, id, on);
    }
}
}
