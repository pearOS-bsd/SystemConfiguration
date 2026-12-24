/* The directory search calls of libSystem that configd's plug-in loader uses (not in the open headers). */
#pragma once
typedef unsigned int sysdir_search_path_enumeration_state;
typedef enum { SYSDIR_DIRECTORY_LIBRARY = 5 } sysdir_search_path_directory_t;
typedef enum { SYSDIR_DOMAIN_MASK_USER = 1, SYSDIR_DOMAIN_MASK_LOCAL = 2, SYSDIR_DOMAIN_MASK_NETWORK = 4, SYSDIR_DOMAIN_MASK_SYSTEM = 8 } sysdir_search_path_domain_mask_t;
sysdir_search_path_enumeration_state sysdir_start_search_path_enumeration(sysdir_search_path_directory_t dir, sysdir_search_path_domain_mask_t domainMask);
sysdir_search_path_enumeration_state sysdir_get_next_search_path_enumeration(sysdir_search_path_enumeration_state state, char *path);
