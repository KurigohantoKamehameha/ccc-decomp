struct Shape { char name[0x2C]; int flags; char pad[0x38 - 0x30]; };
struct ModelData { char pad[0x18]; int shape_count; struct Shape *shapes; };
struct Model { int flags; struct ModelData *data; };
int Model_SetShapeVisible(struct Model *, const char *, int);
int strcmp(const char *, const char *);
void Model_ShowShape(struct Model *m, const char *name, unsigned char show) {
    struct Shape *s = 0;
    int i;
    if (m->data == 0) return;
    if (m->flags & 0x20) {
        Model_SetShapeVisible(m, name, show);
        return;
    }
    for (i = 0; i < m->data->shape_count; i++) {
        s = &m->data->shapes[i];
        if (!name || strcmp(s->name, name) == 0) {
            if (!show) s->flags |= 1;
            else s->flags &= ~1;
        }
    }
}
