#include "github_formatter.h"

#include <stdio.h>

#define HEADER_DASHES 30

static void printHeader(const char* title, int dashes)
{
    printf("\n");
    printf("%s\n", title);

    for (int i = 0; i < dashes; i++)
        printf("-");

    printf("\n");
}

void printGitHubUser(GitHubUser* user)
{
    printHeader("GitHub User", HEADER_DASHES);

    printf("Name        : %s\n", user->name);
    printf("Username    : %s\n", user->login);
    printf("Followers   : %d\n", user->followers);
    printf("Following   : %d\n", user->following);
    printf("Repositories: %d\n", user->publicRepos);
    printf("Location    : %s\n", user->location);
    printf("Bio         : %s\n", user->bio);
    printf("\n");
}

void printGitHubRepo(GitHubRepo* repo)
{
    printHeader("Repository", HEADER_DASHES);

    printf("Name         : %s\n", repo->name);
    printf("Owner        : %s\n", repo->owner);
    printf("Description  : %s\n", repo->description);
    printf("Language     : %s\n", repo->language);
    printf("Stars        : %d\n", repo->stars);
    printf("Forks        : %d\n", repo->forks);
    printf("Watchers     : %d\n", repo->watchers);
    printf("Open Issues  : %d\n", repo->openIssues);
    printf("License      : %s\n", repo->license);
    printf("Homepage     : %s\n", repo->homepage);
    printf("\n");
}

void printGitHubIssues(GitHubIssue issues[], int count)
{
    printHeader("Open Issues", HEADER_DASHES);

    for (int i = 0; i < count; i++)
        printf("#%-8d %s\n", issues[i].number, issues[i].title);

    printf("\n");
}

void printGitHubRelease(GitHubRelease* release)
{
    printHeader("Latest Release", HEADER_DASHES);

    printf("Version     : %s\n", release->tag);
    printf("Name        : %s\n", release->name);
    printf("Published   : %s\n", release->published);
    printf("\nRelease Notes\n");
    printHeader("Release Notes", HEADER_DASHES);
    printf("%.500s\n", release->body);
    printf("\n");
}
