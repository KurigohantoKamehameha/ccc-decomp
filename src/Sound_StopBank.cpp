struct O { char pad[0xA4]; int ids[0xF1]; };
extern "C" void SeVoice_ReleaseBankNotes(int);
extern "C" void Sound_StopBank(O* o, int i){ if (i < 0 || i > 0xF0) return; if (o->ids[i] == -1) return; SeVoice_ReleaseBankNotes(o->ids[i]); }
