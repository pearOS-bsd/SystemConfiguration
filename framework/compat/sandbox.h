/* sandbox_check(3) as libsystem_sandbox exports it (values as WebKit's SPI headers have them). */
#pragma once
#include <unistd.h>
enum sandbox_filter_type { SANDBOX_FILTER_NONE, SANDBOX_FILTER_PATH, SANDBOX_FILTER_GLOBAL_NAME };
extern const enum sandbox_filter_type SANDBOX_CHECK_NO_REPORT;
int sandbox_check(pid_t pid, const char *operation, enum sandbox_filter_type type, ...);
