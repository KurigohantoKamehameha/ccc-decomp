typedef struct {char pad[0x10];int length,frame;float start,end;int f20,mode;} State;
float LookTurn_Ease(State *s)
{
    float result = 0;
    float t = (float)s->frame, n = (float)s->length;
    switch (s->mode) {
    case 0:
        result = s->start + (s->end - s->start) * (t / n);
        break;
    case 1:
        {
            float start = s->start, b = n + 1.0f, a = n * 2.0f - t;
            float endValue = s->end;
            result = start + ((((a + 1.0f) * t) * 0.5f) * (endValue - start)) / ((b * n) * 0.5f);
            break;
        }
    case 2:
        result = s->start + ((((t - 1.0f) * t) * 0.5f) * (s->end - s->start)) / (((n - 1.0f) * n) * 0.5f);
        break;
    }
    return result;
}
