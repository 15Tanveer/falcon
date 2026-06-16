#ifndef FALCON_RESPONSE_H
#define FALCON_RESPONSE_H
#include <stddef.h>
#include <falcon/types.h>
#include <falcon/status.h>
struct Response { int status; KeyValue *headers; size_t header_count; char *body; size_t body_length; int sent; };
void response_init(Response *res); void response_free(Response *res); void res_status(Response *res,HttpStatus status); void res_header(Response *res,const char *name,const char *value); void res_send(Response *res,const char *body); void res_json(Response *res,HttpStatus status,const char *json); char *response_serialize(Response *res,size_t *out_len,int head_only);
#endif
