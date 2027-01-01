#ifndef OS_WEBSERVER_SERVER_H
#define OS_WEBSERVER_SERVER_H

int start_server(int port);
int accept_client(int server_fd);
#endif