#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <falcon/internal.h>
int falcon_accept_loop(Falcon*a,int port){ int s=socket(AF_INET,SOCK_STREAM,0); if(s<0){perror("socket");return -1;} int opt=1; setsockopt(s,SOL_SOCKET,SO_REUSEADDR,&opt,sizeof(opt)); struct sockaddr_in addr; memset(&addr,0,sizeof(addr)); addr.sin_family=AF_INET; addr.sin_addr.s_addr=INADDR_ANY; addr.sin_port=htons((unsigned short)port); if(bind(s,(struct sockaddr*)&addr,sizeof(addr))<0){perror("bind");close(s);return -1;} if(listen(s,128)<0){perror("listen");close(s);return -1;} a->server_fd=s; a->running=1; printf("Falcon listening on port %d\n",port); while(a->running){ int c=accept(s,NULL,NULL); if(c<0){perror("accept");continue;} falcon_handle_connection(a,c); close(c);} close(s); return 0; }
