#pragma once
#include_next <os/log.h>
#include <stdarg.h>
void os_log_with_args(os_log_t log, os_log_type_t type, const char *format, va_list args, void *ret_addr);
