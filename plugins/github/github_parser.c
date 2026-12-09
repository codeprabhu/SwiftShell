#include "github_parser.h"

#include <cjson/cJSON.h>

#include "../../src/services/json/json_util.h"

int parseGitHubUser(const char* json, GitHubUser* user)
{
    cJSON* root = cJSON_Parse(json);
    if (root == NULL)
        return -1;

    jsonString(root, "login", user->login, sizeof(user->login), "N/A");
    jsonString(root, "name", user->name, sizeof(user->name), "N/A");
    jsonString(root, "bio", user->bio, sizeof(user->bio), "N/A");
    jsonString(root, "location", user->location, sizeof(user->location), "N/A");

    user->followers = jsonInt(root, "followers");
    user->following = jsonInt(root, "following");
    user->publicRepos = jsonInt(root, "public_repos");

    cJSON_Delete(root);
    return 0;
}

int parseGitHubRepo(const char* json, GitHubRepo* repo)
{
    cJSON* root = cJSON_Parse(json);
    if (root == NULL)
        return -1;

    jsonString(root, "name", repo->name, sizeof(repo->name), "N/A");
    jsonString(root, "description", repo->description, sizeof(repo->description), "N/A");
    jsonString(root, "language", repo->language, sizeof(repo->language), "N/A");
    jsonString(root, "homepage", repo->homepage, sizeof(repo->homepage), "N/A");

    repo->stars = jsonInt(root, "stargazers_count");
    repo->forks = jsonInt(root, "forks_count");
    repo->watchers = jsonInt(root, "watchers_count");
    repo->openIssues = jsonInt(root, "open_issues_count");

    cJSON* owner = cJSON_GetObjectItem(root, "owner");
    if (owner)
        jsonString(owner, "login", repo->owner, sizeof(repo->owner), "N/A");

    cJSON* license = cJSON_GetObjectItem(root, "license");
    if (license)
        jsonString(license, "spdx_id", repo->license, sizeof(repo->license), "N/A");

    cJSON_Delete(root);
    return 0;
}

int parseGitHubIssues(const char* json, GitHubIssue issues[], int maxIssues)
{
    cJSON* root = cJSON_Parse(json);
    if (root == NULL)
        return -1;

    if (!cJSON_IsArray(root)) {
        cJSON_Delete(root);
        return -1;
    }

    int count = cJSON_GetArraySize(root);
    if (count > maxIssues)
        count = maxIssues;

    for (int i = 0; i < count; i++) {
        cJSON* issue = cJSON_GetArrayItem(root, i);
        issues[i].number = jsonInt(issue, "number");
        jsonString(issue, "title", issues[i].title, sizeof(issues[i].title), "N/A");
        jsonString(issue, "state", issues[i].state, sizeof(issues[i].state), "N/A");
    }

    cJSON_Delete(root);
    return count;
}

int parseGitHubRelease(const char* json, GitHubRelease* release)
{
    cJSON* root = cJSON_Parse(json);
    if (root == NULL)
        return -1;

    jsonString(root, "tag_name", release->tag, sizeof(release->tag), "N/A");
    jsonString(root, "name", release->name, sizeof(release->name), "N/A");
    jsonString(root, "published_at", release->published, sizeof(release->published), "N/A");
    jsonString(root, "body", release->body, sizeof(release->body), "No release notes.");

    cJSON_Delete(root);
    return 0;
}
