#ifndef FALCON_TYPES_H
#define FALCON_TYPES_H
#include <stddef.h>
typedef struct Falcon Falcon; typedef struct Request Request; typedef struct Response Response;
typedef void (*FalconHandler)(Request*, Response*); typedef void (*FalconMiddleware)(Request*, Response*);
typedef struct { char *key; char *value; } KeyValue;
typedef enum { FALCON_GET, FALCON_POST, FALCON_PUT, FALCON_PATCH, FALCON_DELETE, FALCON_HEAD, FALCON_OPTIONS } HttpMethod;
const char *falcon_method_name(HttpMethod method); int falcon_method_from_string(const char *s, HttpMethod *out);
#endif
