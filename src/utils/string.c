#include <ctype.h>
#include <stdlib.h>
#include <string.h>
#include <falcon/internal.h>
char *falcon_strdup(const char *s){ if(!s) return NULL; size_t n=strlen(s); char *p=malloc(n+1); if(p) memcpy(p,s,n+1); return p; }
char *falcon_strndup(const char *s,size_t n){ char *p=malloc(n+1); if(p){ memcpy(p,s,n); p[n]=0; } return p; }
static int eqci(const char*a,const char*b){ while(*a&&*b){ if(tolower((unsigned char)*a++)!=tolower((unsigned char)*b++)) return 0;} return !*a&&!*b; }
int kv_set(KeyValue **items,size_t *count,const char *k,const char *v){ KeyValue *n=realloc(*items,(*count+1)*sizeof(**items)); if(!n) return -1; *items=n; (*items)[*count].key=falcon_strdup(k?k:""); (*items)[*count].value=falcon_strdup(v?v:""); if(!(*items)[*count].key||!(*items)[*count].value) return -1; (*count)++; return 0; }
const char *kv_get(KeyValue *items,size_t count,const char *key,int ci){ for(size_t i=0;i<count;i++) if((ci&&eqci(items[i].key,key))||(!ci&&strcmp(items[i].key,key)==0)) return items[i].value; return NULL; }
void kv_free(KeyValue *items,size_t count){ for(size_t i=0;i<count;i++){ free(items[i].key); free(items[i].value);} free(items); }
char *url_decode(const char *s){ char *o=malloc(strlen(s)+1),*p=o; if(!o)return NULL; for(;*s;s++){ if(*s=='%'&&isxdigit((unsigned char)s[1])&&isxdigit((unsigned char)s[2])){ char h[3]={s[1],s[2],0}; *p++=(char)strtol(h,NULL,16); s+=2;} else *p++=(*s=='+')?' ':*s;} *p=0; return o; }
