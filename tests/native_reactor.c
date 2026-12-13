/* SPDX-License-Identifier: Apache-2.0 */
#include "../native/reactor.h"
#include <sys/socket.h>
#include <unistd.h>
#include <stdio.h>
#define CHECK(x) do {if(!(x)){fprintf(stderr,"failed: %s\n",#x);return 1;}}while(0)
int main(void){
    rill_native_reactor r; rill_reactor_init(&r);
    int fd[2];CHECK(socketpair(AF_UNIX,SOCK_STREAM,0,fd)==0);
    fd_set rd,wr,ex;FD_ZERO(&rd);FD_ZERO(&wr);FD_ZERO(&ex);FD_SET(fd[0],&rd);
    CHECK(rill_reactor_wait(&r,fd[0],&rd,&wr,&ex,10)==0);
    CHECK(r.timeouts==1);
    CHECK(write(fd[1],"x",1)==1);
    FD_ZERO(&rd);FD_ZERO(&wr);FD_ZERO(&ex);FD_SET(fd[0],&rd);
    CHECK(rill_reactor_wait(&r,fd[0],&rd,&wr,&ex,100)==1);
    CHECK(FD_ISSET(fd[0],&rd)&&r.ready==1&&r.polls==2);
    char byte=0;CHECK(read(fd[0],&byte,1)==1&&byte=='x');
    CHECK(rill_reactor_wait(&r,FD_SETSIZE,&rd,&wr,&ex,0)==-1);
    close(fd[0]);close(fd[1]);return 0;
}
