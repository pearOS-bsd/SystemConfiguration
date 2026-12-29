/*
 * The default names of macOS 26.7.2 (BSD-2-Clause, ours), from the disassembly of the Mac's framework; configd-1405.120.5 does not have them.
 * When no computer name is set, SCDynamicStoreCopyComputerName gives the model name of AppleSystemInfo (or "Mac-<address of en0>", "Mac"; only the latter two
 * with USE_DEFAULT_COMPUTERNAME_WITHOUT_MODEL in the environment), and SCDynamicStoreCopyLocalHostName derives a host name from the computer name (OSServices).
 * build.sh renames the functions of SCDHostName.c to upstream_*.
 */
#include <dlfcn.h>
#include <stdlib.h>
#include <CoreFoundation/CoreFoundation.h>
#include <SystemConfiguration/SystemConfiguration.h>
#include <SystemConfiguration/SCPrivate.h>

CFStringRef upstream_SCDynamicStoreCopyComputerName(SCDynamicStoreRef store, CFStringEncoding *encoding);
CFStringRef upstream_SCDynamicStoreCopyLocalHostName(SCDynamicStoreRef store);

static void *
sym(const char *image, const char *name)
{
	void *h = dlopen(image, RTLD_LAZY);

	return h != NULL ? dlsym(h, name) : NULL;
}

/* upstream gave no name: was it because there is none, and not because it may not be read? */
static int
unset(void)
{
	int status = SCError();

	return status != kSCStatusAccessError && status != 0x2774;	/* missing read entitlement */
}

CFStringRef
SCDynamicStoreCopyComputerName(SCDynamicStoreRef store, CFStringEncoding *encoding)
{
	CFStringRef name = upstream_SCDynamicStoreCopyComputerName(store, encoding);
	SCNetworkInterfaceRef en0;

	if (name != NULL || !unset())
		return name;
	if (getenv("USE_DEFAULT_COMPUTERNAME_WITHOUT_MODEL") == NULL) {
		CFStringRef (*model)(int) = (CFStringRef (*)(int))sym("/System/Library/PrivateFrameworks/AppleSystemInfo.framework/Versions/A/AppleSystemInfo", "ASI_CopyComputerModelName");

		if (model != NULL && (name = model(0)) != NULL)
			return name;
	}
	en0 = _SCNetworkInterfaceCreateWithBSDName(NULL, CFSTR("en0"), 0);
	if (en0 != NULL) {
		CFStringRef address = SCNetworkInterfaceGetHardwareAddressString(en0);

		if (address != NULL) {
			CFMutableStringRef digits = CFStringCreateMutableCopy(NULL, 0, address);

			CFStringFindAndReplace(digits, CFSTR(":"), CFSTR(""), CFRangeMake(0, CFStringGetLength(digits)), 0);
			name = CFStringCreateWithFormat(NULL, NULL, CFSTR("Mac-%@"), digits);
			CFRelease(digits);
		}
		CFRelease(en0);
	}
	return name != NULL ? name : CFRetain(CFSTR("Mac"));
}

CFStringRef
SCDynamicStoreCopyLocalHostName(SCDynamicStoreRef store)
{
	CFStringRef name = upstream_SCDynamicStoreCopyLocalHostName(store);
	CFStringRef (*convert)(CFAllocatorRef, CFStringRef);
	CFStringRef computer, host = NULL;

	if (name != NULL || !unset())
		return name;
	computer = SCDynamicStoreCopyComputerName(store, NULL);
	if (computer != NULL) {
		convert = (CFStringRef (*)(CFAllocatorRef, CFStringRef))sym("/System/Library/Frameworks/CoreServices.framework/Versions/A/Frameworks/OSServices.framework/Versions/A/OSServices", "_CSCopyLocalHostnameForComputerName");
		if (convert != NULL)
			host = convert(NULL, computer);
		CFRelease(computer);
	}
	return host;
}
