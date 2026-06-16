#ifndef FALCON_INTERNAL_H
#define FALCON_INTERNAL_H
#include <falcon/falcon.h>
struct Falcon { FalconRouter *router; FalconMiddlewareChain *middleware; int server_fd; int running; };
int falcon_accept_loop(Falcon *app,int port); int falcon_handle_connection(Falcon *app,int client_fd); int http_parse_request(const char *raw,size_t len,Request *req); char *falcon_strdup(const char *s); char *falcon_strndup(const char *s,size_t n); int kv_set(KeyValue **items,size_t *count,const char *k,const char *v); const char *kv_get(KeyValue *items,size_t count,const char *key,int ci); void kv_free(KeyValue *items,size_t count); char *url_decode(const char *s);
#endif
