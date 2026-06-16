#ifndef FALCON_H
#define FALCON_H
#include <falcon/status.h>
#include <falcon/types.h>
#include <falcon/request.h>
#include <falcon/response.h>
#include <falcon/router.h>
#include <falcon/middleware.h>
Falcon *falcon_create(void); void falcon_destroy(Falcon *app); int falcon_listen(Falcon *app,int port); int falcon_use(Falcon *app,FalconMiddleware mw); int falcon_route(Falcon *app,HttpMethod method,const char *path,FalconHandler handler); int falcon_get(Falcon*,const char*,FalconHandler); int falcon_post(Falcon*,const char*,FalconHandler); int falcon_put(Falcon*,const char*,FalconHandler); int falcon_patch(Falcon*,const char*,FalconHandler); int falcon_delete(Falcon*,const char*,FalconHandler); int falcon_head(Falcon*,const char*,FalconHandler); int falcon_options(Falcon*,const char*,FalconHandler);
#endif
