struct F { char name[0x40]; unsigned int flags; unsigned int state; long long size; void* data; int heap; int create; int release; int link[3]; };
extern "C" void FileTask_Remove(F*);
extern "C" int FileTask_Cancel(F* f){ if (f) { if (f->state != 0x32 && f->state != 0x33) { if (f->state == 0x14) f->state = 0x32; else FileTask_Remove(f); return 1; } } return 0; }
