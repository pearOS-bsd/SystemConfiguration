/* The nw_* calls of libnetwork that configd makes (Network.framework answers at run time; the private header is not open). */
#pragma once
#include <dispatch/dispatch.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <xpc/xpc.h>
#ifdef __OBJC__
typedef id nw_object_t;
#else
typedef void *nw_object_t;
#endif
typedef void *nw_endpoint_t, *nw_path_evaluator_t, *nw_path_t, *nw_resolver_t, *nw_array_t;
#include <xpc/xpc.h>
void network_config_check_interface_settings(xpc_object_t interfaces);
#define NW_NAT64_PREFIX_STR_LENGTH 128
typedef void *nw_parameters_t, *nw_interface_t, *nw_resolver_config_t, *nw_nat64_prefixes_resolver_t;
typedef struct { uint32_t length; uint8_t data[12]; } nw_nat64_prefix_t;	/* the layout nw_nat64_synthesize_v6 of the Mac reads: length first (bytes), then 12 bytes */
typedef void (^nw_nat64_copy_prefixes_block_t)(int32_t num_prefixes, nw_nat64_prefix_t *prefixes);
typedef enum { nw_resolver_protocol_dns53 = 1, nw_resolver_protocol_dot = 2, nw_resolver_protocol_doh = 3 } nw_resolver_protocol_t;
typedef enum { nw_resolver_class_default_direct = 1, nw_resolver_class_designated_direct = 2 } nw_resolver_class_t;
typedef enum { nw_resolver_status_invalid = 0 } nw_resolver_status_t;
void nw_release(void *object);
nw_interface_t nw_interface_create_with_index(unsigned int index);
nw_parameters_t nw_parameters_create(void);
void nw_parameters_require_interface(nw_parameters_t parameters, nw_interface_t interface);
void nw_parameters_set_required_address_family(nw_parameters_t parameters, sa_family_t family);
nw_nat64_prefixes_resolver_t nw_nat64_prefixes_resolver_create(nw_parameters_t parameters);
void nw_nat64_prefixes_resolver_cancel(nw_nat64_prefixes_resolver_t resolver);
void nw_nat64_prefixes_resolver_set_cancel_handler(nw_nat64_prefixes_resolver_t resolver, dispatch_block_t handler);
void nw_nat64_prefixes_resolver_set_update_handler(nw_nat64_prefixes_resolver_t resolver, dispatch_queue_t queue, nw_nat64_copy_prefixes_block_t handler);
void nw_nat64_prefixes_resolver_start(nw_nat64_prefixes_resolver_t resolver);
void nw_nat64_write_prefix_to_string(nw_nat64_prefix_t *prefix, char *buffer, size_t size);
nw_resolver_config_t nw_resolver_config_create(void);
void nw_resolver_config_set_protocol(nw_resolver_config_t config, nw_resolver_protocol_t protocol);
void nw_resolver_config_set_class(nw_resolver_config_t config, nw_resolver_class_t cls);
void nw_resolver_config_set_port(nw_resolver_config_t config, uint16_t port);
void nw_resolver_config_add_name_server(nw_resolver_config_t config, const char *server);
void nw_resolver_config_add_search_domain(nw_resolver_config_t config, const char *domain);
void nw_resolver_config_set_provider_name(nw_resolver_config_t config, const char *name);
void nw_resolver_config_set_provider_path(nw_resolver_config_t config, const char *path);
#ifdef __OBJC__
void *nw_resolver_config_copy_plist_data_ref(nw_resolver_config_t config);
#else
void *nw_resolver_config_copy_plist_data_ref(nw_resolver_config_t config);
#endif
int sa_dst_compare_no_dependencies(const struct sockaddr *a, const struct sockaddr *b);
const char *nw_proxy_config_get_agent_domain(void);
const char *nw_proxy_config_get_system_privacy_proxy_agent_type(void);
