struct F { int handle, id; };
extern "C" F* EventCamBank_Ctor(F* f){ f->handle = 0; f->id = -1; return f; }
