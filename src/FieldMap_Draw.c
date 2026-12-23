typedef struct { unsigned int flags; char pad[0xC]; char data[0x6B0]; } Entry;
typedef struct { Entry *entries; void *context; unsigned char initialized; char gap09[0x57]; int id; char gap64[12]; int value; } State;
extern void RenderTask_UpdateAll(void *);
extern void BgField_ApplyCurrentFog(void);
extern void Model_Draw(void *);
extern void ScreenFx_DrawWave(void);
extern void FieldMap_SetColor(State *, int);
void FieldMap_Draw(State *s)
{
    if (s->context) {
        int i, offset;
        RenderTask_UpdateAll(s->context);
        if (!s->initialized)
            BgField_ApplyCurrentFog();
        i = 0;
        offset = 0;
        do {
            Entry *entry = (Entry *)((char *)s->entries + offset);
            if (entry->flags & 1)
                Model_Draw(entry->data);
            ++i;
            offset += 0x6C0;
        } while (i < 5);
        if (!s->initialized)
            ScreenFx_DrawWave();
        if (s->id >= 0)
            FieldMap_SetColor(s, s->value);
    }
}
