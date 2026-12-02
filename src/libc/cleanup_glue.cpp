struct _glue { struct _glue *_next; };
extern "C" void _free_r(void *, void *);
extern "C" void cleanup_glue(void *ptr, struct _glue *glue){ if (glue->_next) cleanup_glue(ptr, glue->_next); _free_r(ptr, glue); }
