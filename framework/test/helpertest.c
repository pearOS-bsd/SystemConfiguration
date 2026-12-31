/* A program that may not write a preferences file asks SCHelper to do it.  Run as an ordinary user, signed with helpertest.entitlements (write access to
 * "pear-helpertest.plist"); the file is /Library/Preferences/SystemConfiguration/<prefsID>, owned by root.  "denied.plist" is not in the entitlement.
 *     helpertest write|read [prefsID] */
#include <CoreFoundation/CoreFoundation.h>
#include <SystemConfiguration/SystemConfiguration.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void res(const char *what, Boolean ok) { printf("%s: %d error %d\n", what, ok ? 1 : 0, ok ? 0 : SCError()); }

int
main(int argc, char **argv)
{
	setvbuf(stdout, NULL, _IOLBF, 0);
	CFStringRef id = CFStringCreateWithCString(NULL, argc > 2 ? argv[2] : "pear-helpertest.plist", kCFStringEncodingUTF8);
	int write = argc > 1 && !strcmp(argv[1], "write");
	printf("root: %d\n", getuid() == 0);
	SCPreferencesRef p = SCPreferencesCreateWithAuthorization(NULL, CFSTR("helpertest"), id, NULL);
	res("create", p != NULL);
	if (p == NULL) return 1;
	if (write) {
		res("lock", SCPreferencesLock(p, true));
		res("set", SCPreferencesSetValue(p, CFSTR("key"), CFSTR("written")));
		res("commit", SCPreferencesCommitChanges(p));
		res("apply", SCPreferencesApplyChanges(p));
		res("unlock", SCPreferencesUnlock(p));
		SCPreferencesSynchronize(p);
	}
	CFTypeRef v = SCPreferencesGetValue(p, CFSTR("key"));
	char b[64] = "(none)";
	if (v != NULL && CFGetTypeID(v) == CFStringGetTypeID()) CFStringGetCString(v, b, sizeof(b), kCFStringEncodingUTF8);
	printf("value: %s\n", b);
	CFRelease(p);
	return 0;
}
