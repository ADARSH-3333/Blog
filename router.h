#ifndef ROUTER_H
#define ROUTER_H

void parse_request_line (char *request,char *method,char *path);
void route_request (char *path,char *response);

#endif
