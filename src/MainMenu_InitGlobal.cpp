extern "C" char D_08B65000[];
extern "C" char D_08A28BD8[];
extern "C" int MainMenu_Ctor(void*);
extern "C" int __record_needed_destruction(void*);
extern "C" int MainMenu_InitGlobal(void){ MainMenu_Ctor((&D_08B65000)); int r1 = __record_needed_destruction((&D_08A28BD8)); return r1; }
