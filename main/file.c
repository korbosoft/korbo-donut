#include "file.h"

#include <dvm.h>
#include <dirent.h>
#include <fnmatch.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int dvmInitResult;

FileList* create_file_list(void) {
	FileList *list = malloc(sizeof(FileList));
	if (!list) return nullptr;

	list->capacity = 16;
	list->count = 0;
	list->filenames = malloc(list->capacity * sizeof(char *));
	if (!list->filenames) {
		free(list);
		return nullptr;
	}
	return list;
}

static int sort_files(const void *a, const void *b) {
	const char *str1 = *(const char **)a;
	const char *str2 = *(const char **)b;
	return strcmp(str1, str2);
}

static bool append_filename(FileList *list, const char *filename) {
	if (!list || !filename) return false;

	if (list->count >= list->capacity) {
		size_t new_capacity = list->capacity ? list->capacity * 2 : 16;
		char **temp = realloc(list->filenames, new_capacity * sizeof(char *));
		if (!temp) return false;
		list->filenames = temp;
		list->capacity = new_capacity;
	}

	char *copy = strdup(filename);
	if (!copy) return false;

	list->filenames[list->count] = copy;
	list->count++;
	return true;
}

void add_file_to_list(FileList *list, const char *filename) {
	(void)append_filename(list, filename);
}

void free_file_list(FileList *list) {
	if (!list) return;
	for (size_t i = 0; i < list->count; i++) {
		free(list->filenames[i]);
	}
	free(list->filenames);
	free(list);
}

void file_init(void) {
	dvmInitResult = dvmInitDefault();
}

int file_find(FileList *list, const char *path, const char *pattern, const int flags) {
	int count = 0;
	if (!list || !path || !pattern) return 0;

	if (dvmInitResult) {
		char clean_path[512];
		size_t path_len = strlen(path);
		if (path_len == 0 || path_len >= sizeof(clean_path)) return 0;

		memcpy(clean_path, path, path_len + 1);
		while (path_len > 1 && clean_path[path_len - 1] == '/') {
			clean_path[--path_len] = '\0';
		}

		DIR *dir = opendir(clean_path);
		if (dir != nullptr) {
			struct dirent *entry;
			while ((entry = readdir(dir)) != nullptr) {
				if (fnmatch(pattern, entry->d_name, flags) == 0) {
					if (entry->d_type == DT_DIR)
						continue;

					char full_path[512];
					int written;
					if (strcmp(clean_path, "/") == 0) {
						written = snprintf(full_path, sizeof(full_path), "/%s", entry->d_name);
					} else {
						written = snprintf(full_path, sizeof(full_path), "%s/%s", clean_path, entry->d_name);
					}
					if (written < 0 || (size_t)written >= sizeof(full_path)) {
						continue;
					}

					if (append_filename(list, full_path)) {
						count++;
					}
				}
			}
			closedir(dir);

			if (list->count > 0) {
				qsort(list->filenames, list->count, sizeof(char *), sort_files);
			}
		}
	}
	return count;
}

FILE *file_open(const char *filename, const char *mode) {
	if (dvmInitResult) {
		return fopen(filename, mode);
	}
	return nullptr;
}

int file_close(FILE *stream) {
	if (dvmInitResult) {
		return fclose(stream);
	}
	return -1;
}

bool file_exists(const char *filename) {
	FILE *f = file_open(filename, "r");
	if (f) {
		file_close(f);
		return true;
	}
	return false;
}

const char *file_basename(const char *path) {
	if (!path) return "";
	const char *slash = strrchr(path, '/');
	return slash ? slash + 1 : path;
}

void strip_ext(char *filename) {
	char *end = filename + strlen(filename);

	while (end > filename && *end != '.') { --end; }

	if (end > filename)
		*end = '\0';
}
