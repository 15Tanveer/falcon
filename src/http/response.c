#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <falcon/internal.h>
void response_init(Response *r){ memset(r,0,sizeof(*r)); r->status=HTTP_OK; }
void response_free(Response *r){ kv_free(r->headers,r->header_count); free(r->body); }
void res_status(Response *r,HttpStatus s){ r->status=s; }
void res_header(Response *r,const char*n,const char*v){ kv_set(&r->headers,&r->header_count,n,v); }
void res_send(Response *r,const char*b){ free(r->body); r->body=falcon_strdup(b?b:""); r->body_length=strlen(r->body); r->sent=1; }
void res_json(Response *r,HttpStatus s,const char*j){ r->status=s; res_header(r,"Content-Type","application/json"); res_send(r,j); }
char *response_serialize(Response *r,size_t *out,int head){ if(!kv_get(r->headers,r->header_count,"Content-Type",1)) res_header(r,"Content-Type","text/plain; charset=utf-8"); char cl[32]; snprintf(cl,sizeof cl,"%zu",r->body_length); res_header(r,"Content-Length",cl); if(!kv_get(r->headers,r->header_count,"Connection",1)) res_header(r,"Connection","close"); size_t cap=256+r->body_length+r->header_count*128; char *buf=malloc(cap); size_t n=snprintf(buf,cap,"HTTP/1.1 %d %s\r\n",r->status,http_status_reason(r->status)); for(size_t i=0;i<r->header_count;i++) n+=snprintf(buf+n,cap-n,"%s: %s\r\n",r->headers[i].key,r->headers[i].value); n+=snprintf(buf+n,cap-n,"\r\n"); if(!head&&r->body_length){ memcpy(buf+n,r->body,r->body_length); n+=r->body_length;} *out=n; return buf; }
