#ifndef FALCON_ROUTER_H
#define FALCON_ROUTER_H
#include <falcon/types.h>
typedef struct FalconRouter FalconRouter; FalconRouter *router_create(void); void router_destroy(FalconRouter *r); int router_add(FalconRouter *r,HttpMethod m,const char *path,FalconHandler h); FalconHandler router_match(FalconRouter *r,Request *req); int router_path_exists(FalconRouter *r,const char *path);
#endif
