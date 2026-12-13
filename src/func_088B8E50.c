typedef union {
    unsigned int word;
    unsigned char channels[4];
} Color;

typedef struct {
    int field0;
    void *handle;
} Resource;

extern Color func_088E523C(void *, int);
extern void func_088E529C(void *, int, Color);
void func_088B8E50(Resource **resource, const signed short *ids)
{
    int firstId = ids[0];
    int secondId = ids[1];
    if ((firstId | secondId) < 0) {
        return;
    }
    {
        Color first = func_088E523C((*resource)->handle, firstId);
        Color second = func_088E523C((*resource)->handle, secondId);
        unsigned char alpha = first.channels[3];
        first.channels[3] = second.channels[3];
        second.channels[3] = alpha;
        func_088E529C((*resource)->handle, firstId, first);
        func_088E529C((*resource)->handle, secondId, second);
    }
}
