#include <stdlib.h>
#include <falcon/internal.h>
Falcon *falcon_create(void){ Falcon*a=calloc(1,sizeof(Falcon)); if(!a)return NULL; a->router=router_create(); a->middleware=middleware_create(); return a; }
void falcon_destroy(Falcon*a){ if(!a)return; router_destroy(a->router); middleware_destroy(a->middleware); free(a); }
int falcon_listen(Falcon*a,int port){ return falcon_accept_loop(a,port); }
int falcon_use(Falcon*a,FalconMiddleware m){ return middleware_add(a->middleware,m); }
int falcon_route(Falcon*a,HttpMethod m,const char*p,FalconHandler h){ return router_add(a->router,m,p,h); }
int falcon_get(Falcon*a,const char*p,FalconHandler h){return falcon_route(a,FALCON_GET,p,h);} int falcon_post(Falcon*a,const char*p,FalconHandler h){return falcon_route(a,FALCON_POST,p,h);} int falcon_put(Falcon*a,const char*p,FalconHandler h){return falcon_route(a,FALCON_PUT,p,h);} int falcon_patch(Falcon*a,const char*p,FalconHandler h){return falcon_route(a,FALCON_PATCH,p,h);} int falcon_delete(Falcon*a,const char*p,FalconHandler h){return falcon_route(a,FALCON_DELETE,p,h);} int falcon_head(Falcon*a,const char*p,FalconHandler h){return falcon_route(a,FALCON_HEAD,p,h);} int falcon_options(Falcon*a,const char*p,FalconHandler h){return falcon_route(a,FALCON_OPTIONS,p,h);}
