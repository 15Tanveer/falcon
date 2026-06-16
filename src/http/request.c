#include <stdlib.h>
#include <falcon/internal.h>
const char *req_header(Request *req,const char *name){ return req?kv_get(req->headers,req->header_count,name,1):NULL; }
const char *req_query(Request *req,const char *name){ return req?kv_get(req->query_params,req->query_count,name,0):NULL; }
const char *req_param(Request *req,const char *name){ return req?kv_get(req->route_params,req->param_count,name,0):NULL; }
const char *req_body(Request *req){ return req&&req->body?req->body:""; }
void request_free(Request *req){ if(!req)return; free(req->method_str); free(req->path); free(req->version); kv_free(req->headers,req->header_count); kv_free(req->query_params,req->query_count); kv_free(req->route_params,req->param_count); free(req->body); }
