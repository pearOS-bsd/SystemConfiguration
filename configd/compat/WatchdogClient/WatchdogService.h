/* libwatchdog_client of the Mac is not open; configd calls it only where the symbols are present (weak). */
#pragma once
#include <dispatch/dispatch.h>
extern void wd_endpoint_register(const char *service_name) __attribute__((weak_import));
extern void wd_endpoint_add_queue(dispatch_queue_t queue) __attribute__((weak_import));
extern void wd_endpoint_activate(void) __attribute__((weak_import));
