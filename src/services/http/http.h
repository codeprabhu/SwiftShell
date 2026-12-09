#ifndef HTTP_H
#define HTTP_H

#include <stddef.h>

int httpGet(const char* url, char* response, size_t maxSize);

#endif