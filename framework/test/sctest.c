/* Differential test of SystemConfiguration.framework: the same program run against the Mac's framework and against ours (DYLD_FRAMEWORK_PATH); the two outputs
 * are compared (framework/test/run.sh).  Sections: errors constants keys store prefs network reach connection vpn.  Nothing outside the private store keys
 * "pear-test:" and the preferences file in the working directory is written.
 *     sctest SECTION... [names of constants on stdin for "constants"] */
#include <CoreFoundation/CoreFoundation.h>
#include <SystemConfiguration/SystemConfiguration.h>
#include <arpa/inet.h>
#include <dlfcn.h>
#include <net/if.h>
#include <netinet/in.h>
#include <notify.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static void line(const char *what, CFTypeRef v);
static void dump(CFMutableStringRef out, CFTypeRef v, int depth);

static int cmpkeys(const void *a, const void *b) { return CFStringCompare(*(CFStringRef *)a, *(CFStringRef *)b, 0); }

/* a stable text of a property list: dictionary keys sorted, no addresses */
static void dump(CFMutableStringRef out, CFTypeRef v, int depth)
{
	if (v == NULL) { CFStringAppend(out, CFSTR("(null)")); return; }
	CFTypeID t = CFGetTypeID(v);
	if (t == CFDictionaryGetTypeID()) {
		CFIndex n = CFDictionaryGetCount(v);
		const void **k = calloc(n + 1, sizeof(void *));
		CFDictionaryGetKeysAndValues(v, k, NULL);
		qsort(k, n, sizeof(void *), cmpkeys);
		CFStringAppend(out, CFSTR("{"));
		for (CFIndex i = 0; i < n; i++) {
			CFStringAppendFormat(out, NULL, CFSTR("%@="), k[i]);
			dump(out, CFDictionaryGetValue(v, k[i]), depth + 1);
			CFStringAppend(out, CFSTR(";"));
		}
		CFStringAppend(out, CFSTR("}"));
		free(k);
	} else if (t == CFArrayGetTypeID()) {
		CFStringAppend(out, CFSTR("["));
		for (CFIndex i = 0; i < CFArrayGetCount(v); i++) { dump(out, CFArrayGetValueAtIndex(v, i), depth + 1); CFStringAppend(out, CFSTR(",")); }
		CFStringAppend(out, CFSTR("]"));
	} else if (t == CFStringGetTypeID()) {
		CFStringAppendFormat(out, NULL, CFSTR("\"%@\""), v);
	} else if (t == CFNumberGetTypeID()) {
		CFStringAppendFormat(out, NULL, CFSTR("%@"), v);
	} else if (t == CFBooleanGetTypeID()) {
		CFStringAppend(out, CFBooleanGetValue(v) ? CFSTR("true") : CFSTR("false"));
	} else if (t == CFDataGetTypeID()) {
		CFStringAppend(out, CFSTR("<"));
		for (CFIndex i = 0; i < CFDataGetLength(v); i++) CFStringAppendFormat(out, NULL, CFSTR("%02x"), CFDataGetBytePtr(v)[i]);
		CFStringAppend(out, CFSTR(">"));
	} else {
		CFStringRef d = CFCopyTypeIDDescription(t);
		CFStringAppendFormat(out, NULL, CFSTR("(%@)"), d);
		CFRelease(d);
	}
}

static void line(const char *what, CFTypeRef v)
{
	CFMutableStringRef s = CFStringCreateMutable(NULL, 0);
	static char b[1 << 20];
	dump(s, v, 0);
	CFStringGetCString(s, b, sizeof(b), kCFStringEncodingUTF8);
	printf("%s: %s\n", what, b);
	CFRelease(s);
}
static void num(const char *what, long v) { printf("%s: %ld\n", what, v); }
static void res(const char *what, Boolean ok) { printf("%s: %d error %d\n", what, ok ? 1 : 0, ok ? 0 : SCError()); }

static void errors(void)
{
	for (int e = 0; e <= 10; e++) printf("SCErrorString %d: %s\n", e, SCErrorString(e));
	for (int e = 1001; e <= 1008; e++) printf("SCErrorString %d: %s\n", e, SCErrorString(e));
	for (int e = 2001; e <= 2002; e++) printf("SCErrorString %d: %s\n", e, SCErrorString(e));
	for (int e = 3001; e <= 3006; e++) printf("SCErrorString %d: %s\n", e, SCErrorString(e));
}

/* every exported data constant the list on stdin names (_kXXX) */
static void constants(void)
{
	char name[256];
	while (scanf("%255s", name) == 1) {
		if (name[1] != 'k') continue;
		CFTypeRef *p = dlsym(RTLD_DEFAULT, name + 1);
		if (p == NULL) { printf("%s: not found\n", name); continue; }
		line(name, *p);
	}
}

static void keys(void)
{
	CFStringRef s = CFSTR("SRV"), en = CFSTR("en0");
	line("ComputerName", SCDynamicStoreKeyCreateComputerName(NULL));
	line("ConsoleUser", SCDynamicStoreKeyCreateConsoleUser(NULL));
	line("HostNames", SCDynamicStoreKeyCreateHostNames(NULL));
	line("Location", SCDynamicStoreKeyCreateLocation(NULL));
	line("Proxies", SCDynamicStoreKeyCreateProxies(NULL));
	line("Global", SCDynamicStoreKeyCreateNetworkGlobalEntity(NULL, kSCDynamicStoreDomainState, kSCEntNetIPv4));
	line("Interface", SCDynamicStoreKeyCreateNetworkInterface(NULL, kSCDynamicStoreDomainState));
	line("InterfaceEntity", SCDynamicStoreKeyCreateNetworkInterfaceEntity(NULL, kSCDynamicStoreDomainState, en, kSCEntNetLink));
	line("ServiceEntity", SCDynamicStoreKeyCreateNetworkServiceEntity(NULL, kSCDynamicStoreDomainSetup, s, kSCEntNetDNS));
	line("ServiceRoot", SCDynamicStoreKeyCreateNetworkServiceEntity(NULL, kSCDynamicStoreDomainSetup, s, NULL));
}

static int fired;
static void changed(SCDynamicStoreRef store, CFArrayRef keys, void *info)
{
	line("callback keys", keys);
	fired++;
	CFRunLoopStop(CFRunLoopGetCurrent());
}

static void store(void)
{
	SCDynamicStoreRef st = SCDynamicStoreCreate(NULL, CFSTR("sctest"), changed, NULL);
	CFStringRef k1 = CFSTR("pear-test:/one"), k2 = CFSTR("pear-test:/two"), pattern = CFSTR("pear-test:/.*");
	res("create", st != NULL);
	res("set", SCDynamicStoreSetValue(st, k1, CFSTR("v1")));
	res("add existing", SCDynamicStoreAddValue(st, k1, CFSTR("other")));
	res("add", SCDynamicStoreAddTemporaryValue(st, k2, CFSTR("v2")));
	line("get", SCDynamicStoreCopyValue(st, k1));
	line("get missing", SCDynamicStoreCopyValue(st, CFSTR("pear-test:/none")));
	num("missing error", SCError());
	CFArrayRef list = SCDynamicStoreCopyKeyList(st, pattern);
	CFMutableArrayRef sorted = CFArrayCreateMutableCopy(NULL, 0, list);
	CFArraySortValues(sorted, CFRangeMake(0, CFArrayGetCount(sorted)), (CFComparatorFunction)CFStringCompare, NULL);
	line("list", sorted);
	const void *ks[] = { k1, k2 };
	CFArrayRef two = CFArrayCreate(NULL, ks, 2, &kCFTypeArrayCallBacks);
	line("multiple", SCDynamicStoreCopyMultiple(st, two, NULL));
	res("watch", SCDynamicStoreSetNotificationKeys(st, two, NULL));
	CFRunLoopSourceRef src = SCDynamicStoreCreateRunLoopSource(NULL, st, 0);
	CFRunLoopAddSource(CFRunLoopGetCurrent(), src, kCFRunLoopDefaultMode);
	res("change", SCDynamicStoreSetValue(st, k1, CFSTR("v3")));
	CFRunLoopRunInMode(kCFRunLoopDefaultMode, 5, false);
	num("callbacks", fired);
	res("remove", SCDynamicStoreRemoveValue(st, k1));
	res("remove again", SCDynamicStoreRemoveValue(st, k1));
	res("remove two", SCDynamicStoreRemoveValue(st, k2));
	int token = 0; res("notify value", SCDynamicStoreNotifyValue(st, k1));
	(void)token;
	line("computer name", SCDynamicStoreCopyComputerName(st, NULL));
	line("local host name", SCDynamicStoreCopyLocalHostName(st));
	uid_t u; gid_t g;
	line("console user", SCDynamicStoreCopyConsoleUser(st, &u, &g));
	num("console uid", u);
	line("location", SCDynamicStoreCopyLocation(st));
	line("proxies", SCDynamicStoreCopyProxies(st));
}

static void iface(SCNetworkInterfaceRef i)
{
	for (; i != NULL; i = SCNetworkInterfaceGetInterface(i)) {
		line(" type", SCNetworkInterfaceGetInterfaceType(i));
		line(" bsd", SCNetworkInterfaceGetBSDName(i));
		line(" name", SCNetworkInterfaceGetLocalizedDisplayName(i));
		line(" mac", SCNetworkInterfaceGetHardwareAddressString(i));
		line(" config", SCNetworkInterfaceGetConfiguration(i));
		line(" supported", SCNetworkInterfaceGetSupportedInterfaceTypes(i));
		line(" protocols", SCNetworkInterfaceGetSupportedProtocolTypes(i));
		int cur = 0, lo = 0, hi = 0;
		Boolean ok = SCNetworkInterfaceCopyMTU(i, &cur, &lo, &hi);
		printf(" mtu: %d %d %d %d\n", ok, ok ? cur : 0, ok ? lo : 0, ok ? hi : 0);
	}
}

static void service(SCNetworkServiceRef s)
{
	line(" service name", SCNetworkServiceGetName(s));
	num(" enabled", SCNetworkServiceGetEnabled(s));
	iface(SCNetworkServiceGetInterface(s));
	CFArrayRef p = SCNetworkServiceCopyProtocols(s);
	for (CFIndex j = 0; p != NULL && j < CFArrayGetCount(p); j++) {
		SCNetworkProtocolRef pr = (SCNetworkProtocolRef)CFArrayGetValueAtIndex(p, j);
		line(" protocol", SCNetworkProtocolGetProtocolType(pr));
		num("  enabled", SCNetworkProtocolGetEnabled(pr));
		line("  config", SCNetworkProtocolGetConfiguration(pr));
	}
}

/* SCPreferences and SCNetworkConfiguration on a file of our own */
static void prefs(void)
{
	char cwd[1024], path[1100];
	getcwd(cwd, sizeof(cwd));
	snprintf(path, sizeof(path), "%s/sctest-prefs.plist", cwd);
	unlink(path);
	CFStringRef p = CFStringCreateWithCString(NULL, path, kCFStringEncodingUTF8);
	SCPreferencesRef pr = SCPreferencesCreate(NULL, CFSTR("sctest"), p);
	res("create", pr != NULL);
	res("add", SCPreferencesAddValue(pr, CFSTR("a"), CFSTR("1")));
	res("add again", SCPreferencesAddValue(pr, CFSTR("a"), CFSTR("2")));
	res("set", SCPreferencesSetValue(pr, CFSTR("b"), kCFBooleanTrue));
	line("get a", SCPreferencesGetValue(pr, CFSTR("a")));
	line("get none", SCPreferencesGetValue(pr, CFSTR("none")));
	num("none error", SCError());
	const void *k[] = { CFSTR("x") }, *v[] = { CFSTR("y") };
	CFDictionaryRef d = CFDictionaryCreate(NULL, k, v, 1, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
	res("path add", SCPreferencesPathSetValue(pr, CFSTR("/p/q"), d));
	line("path get", SCPreferencesPathGetValue(pr, CFSTR("/p/q")));
	line("path get parent", SCPreferencesPathGetValue(pr, CFSTR("/p")));
	res("path remove", SCPreferencesPathRemoveValue(pr, CFSTR("/p/q")));
	res("remove", SCPreferencesRemoveValue(pr, CFSTR("b")));
	res("lock", SCPreferencesLock(pr, false));
	res("unlock", SCPreferencesUnlock(pr));
	res("commit", SCPreferencesCommitChanges(pr));
	line("keys", SCPreferencesCopyKeyList(pr));

	SCNetworkSetRef set = SCNetworkSetCreate(pr);
	res("set create", set != NULL);
	res("set name", SCNetworkSetSetName(set, CFSTR("Automatic")));
	res("set current", SCNetworkSetSetCurrent(set));
	CFArrayRef all = SCNetworkInterfaceCopyAll();
	for (CFIndex i = 0; all != NULL && i < CFArrayGetCount(all); i++) {
		SCNetworkInterfaceRef ifc = (SCNetworkInterfaceRef)CFArrayGetValueAtIndex(all, i);
		CFStringRef bsd = SCNetworkInterfaceGetBSDName(ifc);
		if (bsd == NULL || !CFStringHasPrefix(bsd, CFSTR("en"))) continue;
		SCNetworkServiceRef s = SCNetworkServiceCreate(pr, ifc);
		res("service create", s != NULL);
		if (s == NULL) continue;
		res("default configuration", SCNetworkServiceEstablishDefaultConfiguration(s));
		res("add to set", SCNetworkSetAddService(set, s));
		service(s);
		SCNetworkProtocolRef ip = SCNetworkServiceCopyProtocol(s, kSCNetworkProtocolTypeIPv4);
		const void *ck[] = { kSCPropNetIPv4ConfigMethod, kSCPropNetIPv4Addresses };
		const void *addr[] = { CFSTR("192.0.2.5") };
		const void *cv[] = { kSCValNetIPv4ConfigMethodManual, CFArrayCreate(NULL, addr, 1, &kCFTypeArrayCallBacks) };
		CFDictionaryRef c = CFDictionaryCreate(NULL, ck, cv, 2, &kCFTypeDictionaryKeyCallBacks, &kCFTypeDictionaryValueCallBacks);
		res("set ipv4", ip != NULL && SCNetworkProtocolSetConfiguration(ip, c));
		res("rename", SCNetworkServiceSetName(s, CFSTR("Test service")));
		res("disable", SCNetworkServiceSetEnabled(s, false));
		service(s);
		res("remove protocol", SCNetworkServiceRemoveProtocolType(s, kSCNetworkProtocolTypeIPv6));
		res("add protocol", SCNetworkServiceAddProtocolType(s, kSCNetworkProtocolTypeIPv6));
		res("remove service", SCNetworkServiceRemove(s));
		break;
	}
	CFArrayRef services = SCNetworkServiceCopyAll(pr);
	num("services left", services ? CFArrayGetCount(services) : -1);
	res("commit", SCPreferencesCommitChanges(pr));
}

static void network(void)
{
	CFArrayRef all = SCNetworkInterfaceCopyAll();
	num("interfaces", all ? CFArrayGetCount(all) : -1);
	for (CFIndex i = 0; all != NULL && i < CFArrayGetCount(all); i++) iface((SCNetworkInterfaceRef)CFArrayGetValueAtIndex(all, i));
	SCPreferencesRef pr = SCPreferencesCreate(NULL, CFSTR("sctest"), NULL);	/* the system's preferences.plist, read only */
	SCNetworkSetRef cur = SCNetworkSetCopyCurrent(pr);
	res("current set", cur != NULL);
	if (cur == NULL) return;
	line("set name", SCNetworkSetGetName(cur));
	line("order", SCNetworkSetGetServiceOrder(cur));
	CFArrayRef s = SCNetworkSetCopyServices(cur);
	for (CFIndex i = 0; s != NULL && i < CFArrayGetCount(s); i++) service((SCNetworkServiceRef)CFArrayGetValueAtIndex(s, i));
	line("computer name", SCDynamicStoreCopyComputerName(NULL, NULL));
}

static void flags(const char *what, SCNetworkReachabilityRef r)
{
	SCNetworkReachabilityFlags f = 0;
	Boolean ok = r != NULL && SCNetworkReachabilityGetFlags(r, &f);
	printf("%s: %d 0x%x\n", what, ok, ok ? f : 0);
}
static void reached(SCNetworkReachabilityRef r, SCNetworkReachabilityFlags f, void *info)
{
	printf("reachability callback: 0x%x\n", f);
	fired++;
	CFRunLoopStop(CFRunLoopGetCurrent());
}
static void addr4(const char *a)
{
	struct sockaddr_in sa = { .sin_len = sizeof(sa), .sin_family = AF_INET };
	inet_pton(AF_INET, a, &sa.sin_addr);
	flags(a, SCNetworkReachabilityCreateWithAddress(NULL, (struct sockaddr *)&sa));
}
static void reach(void)
{
	addr4("127.0.0.1"); addr4("0.0.0.0"); addr4("169.254.0.0"); addr4("10.0.2.2"); addr4("10.0.2.15"); addr4("1.1.1.1"); addr4("224.0.0.1");
	struct sockaddr_in6 s6 = { .sin6_len = sizeof(s6), .sin6_family = AF_INET6 };
	s6.sin6_addr = in6addr_loopback;
	flags("::1", SCNetworkReachabilityCreateWithAddress(NULL, (struct sockaddr *)&s6));
	flags("localhost", SCNetworkReachabilityCreateWithName(NULL, "localhost"));
	flags("no name", SCNetworkReachabilityCreateWithName(NULL, ""));
	struct sockaddr_in sa = { .sin_len = sizeof(sa), .sin_family = AF_INET };
	inet_pton(AF_INET, "127.0.0.1", &sa.sin_addr);
	SCNetworkReachabilityRef r = SCNetworkReachabilityCreateWithAddress(NULL, (struct sockaddr *)&sa);
	res("callback", SCNetworkReachabilitySetCallback(r, reached, NULL));
	fired = 0;
	res("schedule", SCNetworkReachabilityScheduleWithRunLoop(r, CFRunLoopGetCurrent(), kCFRunLoopDefaultMode));
	CFRunLoopRunInMode(kCFRunLoopDefaultMode, 3, false);
	num("callbacks", fired);
	res("unschedule", SCNetworkReachabilityUnscheduleFromRunLoop(r, CFRunLoopGetCurrent(), kCFRunLoopDefaultMode));
}

static void connection(void)
{
	SCNetworkConnectionRef c = SCNetworkConnectionCreateWithServiceID(NULL, CFSTR("00000000-0000-0000-0000-000000000000"), NULL, NULL);
	printf("create: %d error %d\n", c != NULL, c ? 0 : SCError());
	if (c != NULL) { num("status", SCNetworkConnectionGetStatus(c)); line("service", SCNetworkConnectionCopyServiceID(c)); line("statistics", SCNetworkConnectionCopyStatistics(c)); line("extended", SCNetworkConnectionCopyExtendedStatus(c)); }
	CFStringRef s = NULL; CFDictionaryRef o = NULL;
	num("preferences", SCNetworkConnectionCopyUserPreferences(NULL, &s, &o));
	line("service", s); line("options", o);
}

/* what the retired VPN calls answer */
static void vpn(void)
{
	static const char *names[] = { "VPNConfigurationConnectionStart", "VPNConfigurationConnectionStop", "VPNConfigurationCopy", "VPNConfigurationCopyAll",
		"VPNConfigurationCreate", "VPNConfigurationCreateWithOptions", "VPNConfigurationEnableVPNType", "VPNConfigurationGetEnabled", "VPNConfigurationGetName",
		"VPNConfigurationGetStatus", "VPNConfigurationGetTunnelType", "VPNConfigurationIsVPNTypeEnabled", "VPNConfigurationRemove", "VPNConfigurationSet",
		"VPNConfigurationSetEnabled", "VPNConfigurationSetName", "VPNConfigurationValidateCertificate", "VPNCopyLastError" };
	for (unsigned i = 0; i < sizeof(names) / sizeof(names[0]); i++) {
		int (*f)(void *, void *, void *) = dlsym(RTLD_DEFAULT, names[i]);
		if (f == NULL) { printf("%s: not found\n", names[i]); continue; }
		printf("%s: %d\n", names[i], f(NULL, NULL, NULL));
	}
}

int main(int argc, char **argv)
{
	setvbuf(stdout, NULL, _IOLBF, 0);
	for (int i = 1; i < argc; i++) {
		printf("== %s\n", argv[i]);
		if (!strcmp(argv[i], "errors")) errors();
		else if (!strcmp(argv[i], "constants")) constants();
		else if (!strcmp(argv[i], "keys")) keys();
		else if (!strcmp(argv[i], "store")) store();
		else if (!strcmp(argv[i], "prefs")) prefs();
		else if (!strcmp(argv[i], "network")) network();
		else if (!strcmp(argv[i], "reach")) reach();
		else if (!strcmp(argv[i], "connection")) connection();
		else if (!strcmp(argv[i], "vpn")) vpn();
	}
	Dl_info info;
	if (dladdr((void *)SCError, &info)) fprintf(stderr, "framework: %s\n", info.dli_fname);
	return 0;
}
