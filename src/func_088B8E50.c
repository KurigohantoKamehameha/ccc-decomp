typedef union {
    unsigned int word;
    unsigned char channels[4];
} Color;

typedef struct {
    int field0;
    void *handle;
} Resource;

extern Color Mob_GetPartColor(void *, int);
extern void Mob_SetPartColor(void *, int, Color);
void func_088B8E50(Resource **resource, const signed short *ids)
{
    int firstId = ids[0];
    int secondId = ids[1];
    if ((firstId | secondId) < 0) {
        return;
    }
    {
        Color first = Mob_GetPartColor((*resource)->handle, firstId);
        Color second = Mob_GetPartColor((*resource)->handle, secondId);
        unsigned char alpha = first.channels[3];
        first.channels[3] = second.channels[3];
        second.channels[3] = alpha;
        Mob_SetPartColor((*resource)->handle, firstId, first);
        Mob_SetPartColor((*resource)->handle, secondId, second);
    }
}
