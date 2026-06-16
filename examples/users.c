#include <falcon/falcon.h>
void users(Request *req, Response *res){ const char *id=req_param(req,"id"); const char *page=req_query(req,"page"); (void)page; if(id) res_json(res,HTTP_OK,"{\"user\":true}"); else res_json(res,HTTP_OK,"[{\"name\":\"Tanveer\"}]"); }
int main(void){ Falcon *app=falcon_create(); falcon_get(app,"/users",users); falcon_get(app,"/users/:id",users); return falcon_listen(app,3000); }
