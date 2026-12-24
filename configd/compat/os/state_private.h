/* os_state of libsystem_trace (the state a process adds to a log archive); not open. */
#pragma once
#include <dispatch/dispatch.h>
#include <stdint.h>
typedef uint64_t os_state_handle_t;
typedef struct os_state_hints_s { uint32_t osh_version; const char *osh_requestor; const char *osh_api_reason; uint32_t osh_api; } *os_state_hints_t;
typedef struct os_state_data_decoder_s { char osdd_library[64]; char osdd_type[64]; } os_state_data_decoder_s;
typedef struct os_state_data_s {
	uint32_t osd_type;
	union { uint32_t osd_data_size; uint32_t osd_size; };
	struct os_state_data_decoder_s osd_decoder;
	char osd_title[64];
	uint8_t osd_data[];
} *os_state_data_t;
#define OS_STATE_DATA_SERIALIZED_NSCF_OBJECT 1
#define OS_STATE_DATA_PROTOCOL_BUFFER 2
#define OS_STATE_DATA_CUSTOM 3
#define OS_STATE_DATA_SIZE_NEEDED(data_size) (sizeof(struct os_state_data_s) + (data_size))
typedef os_state_data_t (^os_state_block_t)(os_state_hints_t hints);
os_state_handle_t os_state_add_handler(dispatch_queue_t queue, os_state_block_t block);
void os_state_remove_handler(os_state_handle_t handle);
#define MAX_STATEDUMP_SIZE 32768
