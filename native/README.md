# Rill native readiness host

The original Noqeri Reactor in src/io.noqeri models readiness supplied by its caller. native/reactor.c provides actual OS readiness to native hosts that already own file descriptor registration, such as libcurl multi and libmicrohttpd. One owner thread can drive multiple nonblocking sockets; no worker threads are created. The API is bounded by FD_SETSIZE and supports timeout and EINTR handling. It is not a replacement for the full Noqeri TaskSlot scheduler, nor an epoll/kqueue implementation. Tern uses this host for its experimental asynchronous gateway.
