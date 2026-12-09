#include "weather_parser.h"

#include <cjson/cJSON.h>

#include "../../src/services/json/json_util.h"

int parseWeather(const char* json, Weather* weather)
{
    cJSON* root = cJSON_Parse(json);
    if (root == NULL)
        return -1;

    cJSON* current = cJSON_GetArrayItem(cJSON_GetObjectItem(root, "current_condition"), 0);
    if (current == NULL) {
        cJSON_Delete(root);
        return -1;
    }

    weather->temperature = (float) jsonFloat(current, "temp_C");
    weather->feelsLike = (float) jsonFloat(current, "FeelsLikeC");
    weather->humidity = jsonInt(current, "humidity");
    weather->windSpeed = (float) jsonFloat(current, "windspeedKmph");

    cJSON* descArray = cJSON_GetObjectItem(current, "weatherDesc");
    cJSON* first = cJSON_IsArray(descArray) ? cJSON_GetArrayItem(descArray, 0) : NULL;

    jsonString(first, "value", weather->description, sizeof(weather->description), "Unknown");

    cJSON_Delete(root);
    return 0;
}
