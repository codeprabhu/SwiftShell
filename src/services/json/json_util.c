#include "json_util.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void jsonString(cJSON* root, const char* key, char* destination, size_t size,
                const char* defaultValue)
{
    cJSON* item = cJSON_GetObjectItem(root, key);

    if (item && cJSON_IsString(item) && item->valuestring)
        snprintf(destination, size, "%s", item->valuestring);
    else
        snprintf(destination, size, "%s", defaultValue);
}

/* Extracts a numeric value from either a JSON number or a numeric string. */
static double jsonNumber(cJSON* root, const char* key)
{
    cJSON* item = cJSON_GetObjectItem(root, key);

    if (cJSON_IsNumber(item))
        return item->valuedouble;

    if (item && cJSON_IsString(item) && item->valuestring)
        return atof(item->valuestring);

    return 0;
}

long jsonInt(cJSON* root, const char* key)
{
    return (long) jsonNumber(root, key);
}

double jsonFloat(cJSON* root, const char* key)
{
    return jsonNumber(root, key);
}