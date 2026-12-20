typedef struct PartPos {
    float x;
    float y;
    int z;
    int w;
} PartPos;
extern const char D_089BD5E8[1];
int Layout_FindPart(void *, const char *);
void Layout_GetPartPos(void *, int, PartPos *);
void PoemTask_GetLightPos(PartPos *out, char *obj) {
    PartPos pos;
    void *l = obj + 0x50;
    pos.x = 0.0f;
    pos.y = 0.0f;
    Layout_GetPartPos(l, Layout_FindPart(l, D_089BD5E8), &pos);
    *out = pos;
}
