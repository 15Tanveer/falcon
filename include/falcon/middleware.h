#ifndef FALCON_MIDDLEWARE_H
#define FALCON_MIDDLEWARE_H
#include <falcon/types.h>
typedef struct FalconMiddlewareChain FalconMiddlewareChain; FalconMiddlewareChain *middleware_create(void); void middleware_destroy(FalconMiddlewareChain *c); int middleware_add(FalconMiddlewareChain *c,FalconMiddleware m); void middleware_run(FalconMiddlewareChain *c,Request *req,Response *res);
#endif
