#ifndef JSON_UTIL_H
#define JSON_UTIL_H

#include <cjson/cJSON.h>
#include <stddef.h>

/* Copies the string field `key` into destination (always NUL-terminated),
 * or defaultValue when the key is missing or not a string. */
void jsonString(cJSON* root, const char* key, char* destination, size_t size,
                const char* defaultValue);

/* Numeric getters that accept both JSON numbers and numeric strings
 * (wttr.in returns quoted numbers, GitHub returns real numbers). */
long jsonInt(cJSON* root, const char* key);
double jsonFloat(cJSON* root, const char* key);

#endif