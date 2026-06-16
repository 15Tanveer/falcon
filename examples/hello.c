#include <stdio.h>
#include <falcon/falcon.h>
void logger(Request *req, Response *res){ (void)res; printf("%s %s\n", req->method_str, req->path); }
void home(Request *req, Response *res){ (void)req; res_json(res, HTTP_OK, "{\"message\":\"Hello from Falcon\"}"); }
int main(void){ Falcon *app=falcon_create(); falcon_use(app, logger); falcon_get(app,"/",home); falcon_listen(app,3000); falcon_destroy(app); return 0; }
