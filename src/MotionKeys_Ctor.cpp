struct F { int keys, count; };
extern "C" F* MotionKeys_Ctor(F* f){ f->keys = 0; f->count = 0; return f; }
