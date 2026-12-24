/* The os_log_pack interface of libsystem_trace that SC_log() uses (the private header is not open): the pack is filled by the library's _os_log_pack_fill, the
 * arguments by the compiler's __builtin_os_log_format.  Measured on macOS 26.7.2: the fixed part is 64 bytes and _os_log_pack_fill returns the address 4 bytes after it
 * (it writes a word for errno first). */
#pragma once
#include <os/log.h>
#include <stdint.h>
#include <stddef.h>
#include <time.h>
typedef struct os_log_pack_s {
	uint64_t olp_continuous_time;
	struct timespec olp_wall_time;
	const void *olp_mh;
	const void *olp_pc;
	const char *olp_format;
	uint8_t olp_reserved[16];
	uint8_t olp_data[0];
} os_log_pack_s, *os_log_pack_t;
extern uint8_t *_os_log_pack_fill(os_log_pack_t pack, size_t size, int saved_errno, const void *dso, const char *fmt);
extern char *os_log_pack_compose(os_log_pack_t pack, os_log_t log, os_log_type_t type, char *buf, size_t size);
extern void os_log_pack_send(os_log_pack_t pack, os_log_t log, os_log_type_t type);
extern void *__dso_handle;
#define os_log_pack_size(fmt, ...) (sizeof(struct os_log_pack_s) + 8 + __builtin_os_log_format_buffer_size(fmt, ##__VA_ARGS__))
#define os_log_pack_decl(name, size) uint8_t name##_storage[size] __attribute__((aligned(16))); os_log_pack_t name = (os_log_pack_t)name##_storage
#define os_log_pack_fill(pack, size, err, fmt, ...) __builtin_os_log_format(_os_log_pack_fill(pack, size, err, &__dso_handle, fmt), fmt, ##__VA_ARGS__)
typedef uint32_t os_log_flags_t;
#include <errno.h>
#define OS_LOG_F_SEND 1
extern char *os_log_pack_send_and_compose(os_log_pack_t pack, os_log_t log, os_log_type_t type, char *buf, size_t size);
#define OS_LOG_F_COMPOSE 2
/* os_log_send_and_compose (SC_log in Objective-C files) by way of the pack functions SCD.c itself uses */
#define os_log_send_and_compose(flags, out, buf, size, log, type, fmt, ...) \
	({ os_log_pack_decl(__sp, os_log_pack_size(fmt, ##__VA_ARGS__)); os_log_pack_fill(__sp, os_log_pack_size(fmt, ##__VA_ARGS__), errno, fmt, ##__VA_ARGS__); \
	   (((flags) & OS_LOG_F_SEND) ? os_log_pack_send_and_compose(__sp, log, type, buf, size) : os_log_pack_compose(__sp, log, type, buf, size)); })
