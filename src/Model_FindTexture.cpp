extern "C" int Model_FindMaterial(void*);
extern "C" int Model_GetTexture(void*, int);
extern "C" int Model_FindTexture(void* o){ return Model_GetTexture(o, Model_FindMaterial(o)); }
