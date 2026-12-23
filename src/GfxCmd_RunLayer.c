typedef struct Node { int type; struct Node *next; } Node;
typedef struct Slot { int pad; Node *head; } Slot;
typedef struct Bank { Slot *slots; int pad; } Bank;
extern Bank *D_08B69AD8;
extern Bank *D_08B69ADC;
extern int D_08A29778;
extern void (*D_08A297A4[])(Node *);
void GfxCmd_RunLayer(int idx, int alt)
{
    Bank *b;
    Node *n;
    int i;
    b = alt ? D_08B69ADC : D_08B69AD8;
    for (i = 0; i < D_08A29778; i++) {
        for (n = b[idx].slots[i].head; n; n = n->next) {
            D_08A297A4[n->type](n);
        }
    }
}
