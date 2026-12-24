/* What the open headers lack and the files of configd need (included first by build.sh). */
#include <Availability.h>
#include <stdatomic.h>
#include <CoreFoundation/CoreFoundation.h>
#include <CoreFoundation/CFMachPort.h>
#include <CoreFoundation/CFRunLoop.h>
#include <CoreFoundation/CFBundle.h>
#include <CoreFoundation/CFUserNotification.h>
#include <mach/mach.h>
#include <dispatch/dispatch.h>
#include <xpc/xpc.h>
xpc_connection_t xpc_dictionary_get_remote_connection(xpc_object_t xdict);
#ifndef CF_ASSUME_NONNULL_BEGIN
#define CF_ASSUME_NONNULL_BEGIN _Pragma("clang assume_nonnull begin")
#define CF_ASSUME_NONNULL_END _Pragma("clang assume_nonnull end")
#endif
#ifndef CF_SWIFT_UNAVAILABLE
#define CF_SWIFT_UNAVAILABLE(msg)
#endif
#ifndef CF_SWIFT_NAME
#define CF_SWIFT_NAME(name)
#endif
