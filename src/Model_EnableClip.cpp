struct F { unsigned int f0; };
extern "C" int Model_EnableClip(F* f){ f->f0 |= 0x8000; return 0; }
