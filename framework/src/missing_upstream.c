/* What the open source of configd-1405.120.5 names but does not contain (BSD-2-Clause, ours).  The values are the Mac's (framework/test compares them). */
#include <CoreFoundation/CoreFoundation.h>
#include <mach/message.h>

/* SCNetworkInterface.c compares interface types with it; the Mac exports both constants */
const CFStringRef kSCNetworkInterfaceTypeCellular = CFSTR("Cellular");

/* the other constants the Mac exports and the open source does not define (values: dlsym on macOS 26.7.2; the constants section of framework/test/sctest.c compares the exported ones) */
const CFStringRef kSCDynamicStoreUseHostServer = CFSTR("UseHostServer");
const CFStringRef kSCEntNetCommCenter = CFSTR("com.apple.CommCenter");
const CFStringRef kSCPropNetCommCenterAllowNetworkAccess = CFSTR("AllowNetworkAccess");
const CFStringRef kSCPropNetCommCenterAvailable = CFSTR("Available");
const CFStringRef kSCValNetInterfaceTypeCellular = CFSTR("Cellular");
const CFStringRef kSCValNetVPNOnDemandRuleInterfaceTypeMatchCellular = CFSTR("Cellular");
const CFStringRef kCFErrorDomainVPNTunnel = CFSTR("com.apple.VPNTunnel");
const CFStringRef kVPNConfigurationKeyCertificateRef = CFSTR("CertificateRef");
const CFStringRef kVPNConfigurationKeyPersistentRef = CFSTR("PersistentRef");
const CFStringRef kVPNConfigurationOptionTunnelType = CFSTR("TunnelType");

/* SCNetworkConnection.c asks the per-app VPN configurations for the service of the calling program; the function (not exported by the Mac's framework) is
 * not published.  pearOS has no per-app VPN configurations: no service matches. */
CFStringRef VPNAppLayerCopyMatchingService(audit_token_t client, pid_t pid, const void *uuid, const void *bundle_id, CFStringRef host_name, CFStringRef account, CFDictionaryRef *match_info);
CFStringRef
VPNAppLayerCopyMatchingService(audit_token_t client, pid_t pid, const void *uuid, const void *bundle_id, CFStringRef host_name, CFStringRef account, CFDictionaryRef *match_info)
{
	return NULL;
}
