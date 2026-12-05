typedef struct {int f0;void *context;const char *format;} Entry;
extern Entry *func_0881E570(int),*func_0881E53C(int);
extern char D_089AFB2C[1]; extern void *memset(void *,int,unsigned int);
extern int sprintf(char *,const char *,...);
extern void func_0881E514(void *,char *,void *,unsigned char);
int func_0881E5D8(int id,void *data,int n,unsigned char alternate,unsigned char option)
{
    char path[128];
    Entry *entry;
    if(alternate) entry=func_0881E570(id);
    else entry=func_0881E53C(id);
    if(entry) {
        void *context;
        memset(path,0,128);
        const char *format=entry->format;
        if(n<0) {sprintf(path,D_089AFB2C,format); context=entry->context;}
        else {sprintf(path,format,n); context=entry->context;}
        func_0881E514(context,path,data,option);
        return 1;
    }
    return 0;
}
