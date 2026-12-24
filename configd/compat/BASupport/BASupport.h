/* BASupport (background assets) is not open; configd calls it only where the symbol is present. */
#pragma once
#include <mach/message.h>
#include <stdbool.h>
extern bool ba_is_process_extension(audit_token_t *token) __attribute__((weak_import));
