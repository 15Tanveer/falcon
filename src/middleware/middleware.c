#include <stdlib.h>
#include <falcon/internal.h>
struct FalconMiddlewareChain{ FalconMiddleware *items; size_t count; };
FalconMiddlewareChain *middleware_create(void){ return calloc(1,sizeof(FalconMiddlewareChain)); }
void middleware_destroy(FalconMiddlewareChain*c){ if(c){ free(c->items); free(c);} }
int middleware_add(FalconMiddlewareChain*c,FalconMiddleware m){ FalconMiddleware*n=realloc(c->items,(c->count+1)*sizeof(*n)); if(!n)return -1; c->items=n; c->items[c->count++]=m; return 0; }
void middleware_run(FalconMiddlewareChain*c,Request*req,Response*res){ for(size_t i=0;c&&i<c->count&&!res->sent;i++) c->items[i](req,res); }
