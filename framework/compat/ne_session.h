/* The NetworkExtension sessions SCNetworkConnection.c drives (libnetworkextension, not open).  Values as the Mac's SystemConfiguration passes and compares them:
 * NESessionTypeVPN 1; get_info 1 statistics, 2 extended status, 3 configuration; events 1 status changed, 2 canceled.  Status: NEVPNStatus's values. */
#pragma once
#include <dispatch/dispatch.h>
#include <mach/mach.h>
#include <sys/types.h>
#include <uuid/uuid.h>
#include <xpc/xpc.h>
#include <stdbool.h>
#define NE_SESSION_VERSION 3
typedef struct ne_session *ne_session_t;
typedef enum { NESessionTypeVPN = 1 } NESessionType_t;
typedef enum { NESessionStatusInvalid, NESessionStatusDisconnected, NESessionStatusConnecting, NESessionStatusConnected, NESessionStatusReasserting, NESessionStatusDisconnecting } ne_session_status_t;
typedef enum { NESessionInfoTypeStatistics = 1, NESessionInfoTypeExtendedStatus = 2, NESessionInfoTypeConfiguration = 3 } NESessionInfoType_t;
typedef enum { NESessionEventStatusChanged = 1, NESessionEventCanceled = 2 } ne_session_event_t;
ne_session_t ne_session_create(uuid_t configuration_id, NESessionType_t type);
void ne_session_retain(ne_session_t session);
void ne_session_release(ne_session_t session);
void ne_session_cancel(ne_session_t session);
void ne_session_set_event_handler(ne_session_t session, dispatch_queue_t queue, void (^handler)(ne_session_event_t event, void *event_data));
void ne_session_get_status(ne_session_t session, dispatch_queue_t queue, void (^handler)(ne_session_status_t status));
void ne_session_get_info(ne_session_t session, NESessionInfoType_t type, dispatch_queue_t queue, void (^handler)(xpc_object_t info));
void ne_session_start_with_options(ne_session_t session, xpc_object_t options);
void ne_session_start_on_behalf_of(ne_session_t session, xpc_object_t options, mach_port_t bootstrap_port, mach_port_t audit_session_port, uid_t uid, gid_t gid, pid_t pid);
void ne_session_stop(ne_session_t session);
void ne_session_send_barrier(ne_session_t session);
bool ne_session_use_as_system_vpn(void);
/* the key of the configuration dictionary ne_session_get_info answers: its value is in the Mac's __cstring */
#define NESMSessionLegacyUserConfigurationKey "SessionLegacyUserConfiguration"
