#include <stdlib.h>
#include <string.h>
#include <falcon/internal.h>
typedef struct { HttpMethod method; char *path; FalconHandler handler; } Route; struct FalconRouter { Route *routes; size_t count; };
FalconRouter *router_create(void){ return calloc(1,sizeof(FalconRouter)); }
void router_destroy(FalconRouter*r){ if(!r)return; for(size_t i=0;i<r->count;i++) free(r->routes[i].path); free(r->routes); free(r); }
int router_add(FalconRouter*r,HttpMethod m,const char*p,FalconHandler h){ Route*n=realloc(r->routes,(r->count+1)*sizeof(Route)); if(!n)return -1; r->routes=n; r->routes[r->count]=(Route){m,falcon_strdup(p),h}; r->count++; return 0; }
static int match(Route*rt,Request*req,int fill){ char *rp=falcon_strdup(rt->path),*pp=falcon_strdup(req->path),*rs,*ps,*rseg,*pseg; int ok=1; rseg=strtok_r(rp,"/",&rs); pseg=strtok_r(pp,"/",&ps); while(rseg||pseg){ if(!rseg||!pseg){ok=0;break;} if(rseg[0]==':'){ if(fill) kv_set(&req->route_params,&req->param_count,rseg+1,pseg); } else if(strcmp(rseg,pseg)!=0){ok=0;break;} rseg=strtok_r(NULL,"/",&rs); pseg=strtok_r(NULL,"/",&ps);} free(rp);free(pp);return ok; }
FalconHandler router_match(FalconRouter*r,Request*req){ for(size_t i=0;i<r->count;i++) if(r->routes[i].method==req->method&&match(&r->routes[i],req,1)) return r->routes[i].handler; return NULL; }
int router_path_exists(FalconRouter*r,const char*p){ Request req={.path=(char*)p}; for(size_t i=0;i<r->count;i++) if(match(&r->routes[i],&req,0)) return 1; return 0; }
