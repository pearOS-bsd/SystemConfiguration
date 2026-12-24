/* The os_log interface as libsystem_trace exports it (the SDK headers of the Mac are not open; the ABI: _os_log_impl with the arguments packed by
 * __builtin_os_log_format). */
#pragma once
#include <stdint.h>
#include <stdbool.h>
#include <os/object.h>
typedef struct os_log_s *os_log_t;
typedef uint8_t os_log_type_t;
#define OS_LOG_TYPE_DEFAULT ((os_log_type_t)0x00)
#define OS_LOG_TYPE_INFO ((os_log_type_t)0x01)
#define OS_LOG_TYPE_DEBUG ((os_log_type_t)0x02)
#define OS_LOG_TYPE_ERROR ((os_log_type_t)0x10)
#define OS_LOG_TYPE_FAULT ((os_log_type_t)0x11)
extern struct os_log_s _os_log_default;
#define OS_LOG_DEFAULT ((os_log_t)&_os_log_default)
extern void *__dso_handle;
extern os_log_t os_log_create(const char *subsystem, const char *category);
extern bool os_log_type_enabled(os_log_t log, os_log_type_t type);
extern void _os_log_impl(void *dso, os_log_t log, os_log_type_t type, const char *format, uint8_t *buf, uint32_t size);
#define os_log_with_type(log, type, fmt, ...) do { \
	os_log_t __ol = (log); os_log_type_t __ot = (type); \
	if (os_log_type_enabled(__ol, __ot)) { uint8_t __ob[__builtin_os_log_format_buffer_size(fmt, ##__VA_ARGS__)] __attribute__((aligned(16))); \
		_os_log_impl(&__dso_handle, __ol, __ot, fmt, (uint8_t *)__builtin_os_log_format(__ob, fmt, ##__VA_ARGS__), (uint32_t)sizeof(__ob)); } } while (0)
#define os_log(log, fmt, ...) os_log_with_type(log, OS_LOG_TYPE_DEFAULT, fmt, ##__VA_ARGS__)
#define os_log_info(log, fmt, ...) os_log_with_type(log, OS_LOG_TYPE_INFO, fmt, ##__VA_ARGS__)
#define os_log_debug(log, fmt, ...) os_log_with_type(log, OS_LOG_TYPE_DEBUG, fmt, ##__VA_ARGS__)
#define os_log_error(log, fmt, ...) os_log_with_type(log, OS_LOG_TYPE_ERROR, fmt, ##__VA_ARGS__)
#define os_log_fault(log, fmt, ...) os_log_with_type(log, OS_LOG_TYPE_FAULT, fmt, ##__VA_ARGS__)
#define os_log_info_enabled(log) os_log_type_enabled(log, OS_LOG_TYPE_INFO)
#define os_log_debug_enabled(log) os_log_type_enabled(log, OS_LOG_TYPE_DEBUG)
