struct PMF { int a; int b; };
struct O { struct PMF current; struct PMF previous; int phase; int entry; int menuRow; int voiceRow; int scroll; int textPage; unsigned char started; unsigned char finished; unsigned char f16; unsigned char imageShown; };
extern "C" struct PMF D_089B9B44;
extern "C" struct O *SgState_Ctor(struct O *s){ s->current = D_089B9B44; s->previous = D_089B9B44; s->phase = 0; s->entry = 0; s->menuRow = 0; s->voiceRow = 0; s->scroll = 0; s->textPage = -1; s->started = 0; s->finished = 0; s->f16 = 0; s->imageShown = 0; return s; }
