/* What the open headers lack and SystemConfiguration.framework's files use (after configd/compat/prelude.h).  The code behind the declarations is in the
 * libraries dyld finds at run time (the Mac's shared cache). */
#define DYLD_DRIVERKIT_UNAVAILABLE
#define DYLD_EXCLAVEKIT_UNAVAILABLE
#include <spawn.h>
#include <stdbool.h>
#include <CoreFoundation/CoreFoundation.h>
#include <Security/Security.h>
Boolean CFPreferencesAppValueIsForced(CFStringRef key, CFStringRef applicationID);
bool os_variant_has_internal_content(const char *subsystem);
bool ne_session_always_on_vpn_configs_present(void);
SecTaskRef SecTaskCreateFromSelf(CFAllocatorRef allocator);
typedef struct __SecTrustedApplication *SecTrustedApplicationRef;
OSStatus SecTrustedApplicationCreateFromPath(const char *path, SecTrustedApplicationRef *app);
OSStatus AuthorizationMakeExternalForm(AuthorizationRef authorization, AuthorizationExternalForm *extForm);
OSStatus SecAccessCreate(CFStringRef descriptor, CFArrayRef trustedlist, SecAccessRef *accessRef);
/* SCPrivate.h of the open source lacks this option; the value is in the Mac's __cstring beside the other options */
#define kSCNetworkReachabilityOptionSourceAppAuditToken CFSTR("SourceAppAuditToken")
#define kSCNetworkReachabilityOptionSourceAppBundleIdentifier CFSTR("SourceAppBundleIdentifier")
#include <bsm/libbsm.h>
gid_t audit_token_to_egid(audit_token_t atoken);
#include <mach/message.h>
CFStringRef VPNAppLayerCopyMatchingService(audit_token_t client, pid_t pid, const void *uuid, const void *bundle_id, CFStringRef host_name, CFStringRef account, CFDictionaryRef *match_info);
extern const CFStringRef kSCNetworkInterfaceTypeCellular;
