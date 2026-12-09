#include "github_plugin.h"

#include <stdio.h>
#include <string.h>

#include "github_formatter.h"
#include "github_parser.h"
#include "github_service.h"

#define MAX_HTTP_SIZE (1024 * 1024)

/* One shared buffer: a 1 MB stack array per handler would cost 4 MB of stack. */
static char response[MAX_HTTP_SIZE];

/* Splits "owner/repo" into two 128-byte buffers. Returns 0 on success, -1 otherwise. */
static int splitRepo(const char* arg, char* owner, char* repo)
{
    return sscanf(arg, "%127[^/]/%127s", owner, repo) == 2 ? 0 : -1;
}

static void handleUser(int argc, char** argv)
{
    if (argc < 3) {
        printf("Usage:\n");
        printf("github user <username>\n");
        return;
    }

    GitHubUser user;

    if (getUser(argv[2], response, sizeof(response)) != 0) {
        printf("Request failed.\n");
        return;
    }
    if (parseGitHubUser(response, &user) != 0) {
        printf("Failed to parse JSON.\n");
        return;
    }

    printGitHubUser(&user);
}

static void handleRepo(int argc, char** argv)
{
    if (argc < 3) {
        printf("Usage:\n");
        printf("github repo owner/repository\n");
        return;
    }

    char owner[128];
    char repoName[128];
    if (splitRepo(argv[2], owner, repoName) != 0) {
        printf("Format: owner/repository\n");
        return;
    }

    GitHubRepo repo;

    if (getRepo(owner, repoName, response, sizeof(response)) != 0) {
        printf("Request failed.\n");
        return;
    }

    if (parseGitHubRepo(response, &repo) != 0) {
        printf("Parse failed.\n");
        return;
    }
    printGitHubRepo(&repo);
}

static void handleIssues(int argc, char** argv)
{
    if (argc < 3) {
        printf("Usage:\ngithub issues owner/repo\n");
        return;
    }

    char owner[128];
    char repo[128];
    if (splitRepo(argv[2], owner, repo) != 0) {
        printf("Invalid format.\n");
        return;
    }

    GitHubIssue issues[10];

    if (getIssues(owner, repo, response, sizeof(response)) != 0) {
        printf("Request failed.\n");
        return;
    }

    int count = parseGitHubIssues(response, issues, 10);
    if (count < 0) {
        printf("Parse failed.\n");
        return;
    }
    printGitHubIssues(issues, count);
}

static void handleReleases(int argc, char** argv)
{
    if (argc < 3) {
        printf("Usage:\ngithub releases owner/repo\n");
        return;
    }

    char owner[128];
    char repo[128];
    if (splitRepo(argv[2], owner, repo) != 0) {
        printf("Invalid format.\n");
        return;
    }

    GitHubRelease release;

    if (getLatestRelease(owner, repo, response, sizeof(response)) != 0) {
        printf("Request failed.\n");
        return;
    }

    if (parseGitHubRelease(response, &release) != 0) {
        printf("Parse failed.\n");
        return;
    }
    printGitHubRelease(&release);
}

static const struct
{
    const char* name;
    void (*handler)(int, char**);
} commands[] = {{"user", handleUser},
                {"repo", handleRepo},
                {"issues", handleIssues},
                {"releases", handleReleases}};

void github_execute(int argc, char** argv)
{
    if (argc < 2) {
        printf("GitHub CLI\n\n");
        printf("Usage:\n");
        printf("  github user <username>\n");
        printf("  github repo <owner/repository>\n");
        printf("  github issues <owner/repository>\n");
        printf("  github releases <owner/repository>\n");
        return;
    }

    size_t count = sizeof(commands) / sizeof(commands[0]);

    for (size_t i = 0; i < count; i++) {
        if (strcmp(argv[1], commands[i].name) == 0) {
            commands[i].handler(argc, argv);
            return;
        }
    }

    printf("Unknown GitHub command: %s\n", argv[1]);
    printf("Try: github user | repo | issues | releases\n");
}

Plugin githubPlugin = {.name = "github", .description = "GitHub CLI", .execute = github_execute};
