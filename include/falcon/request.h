#ifndef FALCON_REQUEST_H
#define FALCON_REQUEST_H
#include <stddef.h>
#include <falcon/types.h>
struct Request { HttpMethod method; char *method_str; char *path; char *version; KeyValue *headers; size_t header_count; KeyValue *query_params; size_t query_count; KeyValue *route_params; size_t param_count; char *body; size_t content_length; };
const char *req_header(Request *req,const char *name); const char *req_query(Request *req,const char *name); const char *req_param(Request *req,const char *name); const char *req_body(Request *req); void request_free(Request *req);
#endif
