#ifndef EXPLORER_DASHBOARD_H
#define EXPLORER_DASHBOARD_H

#include "../models/file_entry.h"

void renderFileDashboard(const char* path, const FileEntry* entries, int count, int selected);

#endif
