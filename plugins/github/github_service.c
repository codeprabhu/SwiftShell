#include "github_service.h"

#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "../src/services/http/http.h"

/* Builds the URL from a printf-style format and fetches it. */
static int fetchGitHub(char* response, size_t size, const char* format, ...)
{
    va_list args;
    char url[512];

    va_start(args, format);
    vsnprintf(url, sizeof(url), format, args);
    va_end(args);

    return httpGet(url, response, size);
}

int getUser(const char* username, char* response, size_t size)
{
    return fetchGitHub(response, size, "https://api.github.com/users/%s", username);
}

int getRepo(const char* owner, const char* repo, char* response, size_t size)
{
    return fetchGitHub(response, size, "https://api.github.com/repos/%s/%s", owner, repo);
}

int getIssues(const char* owner, const char* repo, char* response, size_t size)
{
    return fetchGitHub(response, size, "https://api.github.com/repos/%s/%s/issues", owner, repo);
}

int getLatestRelease(const char* owner, const char* repo, char* response, size_t size)
{
    return fetchGitHub(response, size, "https://api.github.com/repos/%s/%s/releases/latest", owner,
                       repo);
}
