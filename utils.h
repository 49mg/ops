#ifndef UTILS_H
#define UTILS_H
#include <stdbool.h>

int read_and_save_service_log(const char *service_name, bool is_saved);

bool is_service_name_safe(const char* service_name);

#endif
