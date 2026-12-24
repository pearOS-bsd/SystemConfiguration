#!/bin/sh
# Apple's configd (upstream/configd, APSL 2.0, unmodified) with its built-in plug-ins (IPMonitor, InterfaceNamer, KernelEventMonitor, LinkConfiguration, PreferencesMonitor,
# QoSMarking) as one Mach-O daemon, built on FreeBSD without a Mac: clang for x86_64-apple-macosx + ld64.lld and the header tree of dyld/tools/sdk.
#   sh build.sh [OUTDIR]     SDK_WORK (default /root/oss) = where dyld/tools/sdk was run; IOKIT = the IOKit repository
# Symbols bind at run time to the libraries dyld finds (flat namespace).  SURVEY=1 compiles everything and reports, without linking.
set -e
H="$(cd "$(dirname "$0")" && pwd)"; R="$H/.."; U="$R/upstream/configd"; O="$(mkdir -p "${1:-$H/out}" && cd "${1:-$H/out}" && pwd)"
W="${SDK_WORK:-/root/oss}"; IOKIT="${IOKIT:-$R/../IOKit}"
I="$W/sdk/usr/include"
RES=$(ls -d /usr/local/llvm*/lib/clang/*/include 2>/dev/null | tail -1); LD=$(ls /usr/local/llvm*/bin/ld64.lld 2>/dev/null | tail -1); CC="${CC:-/usr/local/llvm21/bin/clang}"
MIG="$W/build/mig/migcom"
for f in "$U/configd.tproj/configd.m" "$MIG" "$I/mach/mach.h"; do [ -e "$f" ] || { echo "missing: $f" >&2; exit 1; }; done
for p in Libnotify launchd mDNSResponder libresolv IONetworkingFamily ppp; do [ -d "$W/$p" ] || git clone -q --depth 1 "https://github.com/apple-oss-distributions/$p" "$W/$p"; done

# the header tree: what the SDK of a Mac would give, gathered from the open sources
F="$O/hdr"; rm -rf "$F" "$O/o" "$O/mig"; mkdir -p "$F/SystemConfiguration" "$F/IOKit" "$F/DiskArbitration" "$F/dispatch" "$F/os" "$F/mach" "$F/servers" "$F/net" "$F/netinet" "$F/netinet6" "$F/sys" "$O/o" "$O/mig"
cp "$U"/SystemConfiguration.fproj/*.h "$F/SystemConfiguration/"
cp "$U"/nwi/*.h "$U"/dnsinfo/*.h "$F/"
cp -R "$W/xnu/iokit/IOKit/." "$F/IOKit/"; cp "$IOKIT"/upstream/IOKitUser/*.h "$F/IOKit/"
for d in pwr_mgt kext hid network usb ps; do s="$IOKIT/upstream/IOKitUser/$d.subproj"; [ -d "$s" ] && { mkdir -p "$F/IOKit/$d"; cp "$s"/*.h "$F/IOKit/$d/" 2>/dev/null || true; }; done
cp "$IOKIT"/upstream/DiskArbitration/DiskArbitration/*.h "$F/DiskArbitration/"
cp "$W"/libdispatch/private/*.h "$F/dispatch/"; cp "$W"/libdispatch/os/*.h "$W"/xnu/libkern/os/*.h "$F/os/"; cp "$W"/libplatform/private/os/*.h "$F/os/" 2>/dev/null || true; mkdir -p "$F/device"; cp "$W"/xnu/osfmk/device/*.h "$F/device/"
# the network headers of XNU with their private parts (-DPRIVATE): the dyld tree has the public halves
for d in net netinet netinet6 sys; do cp "$W"/xnu/bsd/$d/*.h "$F/$d/"; done
# rtadv.c, stf.c and manual_v6.c define KERNEL_PRIVATE around in6_var.h: the Mac's header is unifdef'd (nothing of it in in6_var.h), these are not
sed -i.bak "1s/^/#undef KERNEL_PRIVATE\n/" "$F/netinet6/in6_var.h"; rm -f "$F/netinet6/in6_var.h.bak"
cp -Rn "$W"/xnu/libsyscall/mach/mach/. "$F/mach/" 2>/dev/null || true; cp "$W"/xnu/osfmk/mach/notify.h "$F/mach/"
cp "$W"/launchd/liblaunch/bootstrap.h "$F/servers/"; cp "$W"/launchd/liblaunch/vproc*.h "$F/"
cp "$W"/Libnotify/notify.h "$W"/Libnotify/notify_keys.h "$W"/xnu/libsyscall/wrappers/libproc/libproc.h "$F/"
cp "$W"/mDNSResponder/mDNSShared/dns_sd.h "$W"/mDNSResponder/mDNSShared/dns_sd_private.h "$F/" 2>/dev/null || true
cp "$W"/Libinfo/gen.subproj/ifaddrs.h "$W"/Libinfo/lookup.subproj/netdb_async.h "$F/"; cp "$W"/libresolv/resolv.h "$F/"; mkdir -p "$F/arpa" "$F/firehose"; cp "$W"/libresolv/nameser.h "$F/arpa/"; cp "$W"/Libc/os/boot_mode_private.h "$F/os/"; cp "$W"/xnu/libkern/firehose/*.h "$F/firehose/"; true
mkdir -p "$F/System/kern" "$F/IOKit/network"; cp "$W"/xnu/osfmk/kern/cs_blobs.h "$F/System/kern/"
# IOKit/network/*: the headers of IONetworkingFamily are C++ for the kernel; user space only takes their registry names
for h in IONetworkController IONetworkInterface IONetworkStack IONetworkMedium IOEthernetInterface IOEthernetController; do
	s=$(find "$W/IONetworkingFamily/" -name "$h.h" | head -1); [ -n "$s" ] || continue
	{ echo "#pragma once"; grep -hE '^#define[[:space:]]+kIO[A-Za-z0-9_]+[[:space:]]+("|0x|[0-9]|kIO)' "$s"; sed -n '/^#ifdef KERNEL/q;/^enum/,/^};/p' "$s"; } > "$F/IOKit/network/$h.h"
done
mkdir -p "$F/ppp"; cp "$W"/ppp/Controller/PPPControllerPriv.h "$W"/ppp/Controller/ppp_msg.h "$F/ppp/"
cp -R "$H/compat/." "$F/"
# the commpage headers (assemble-sdk.sh leaves them to build-dyld.sh)
for d in machine i386; do mkdir -p "$F/$d" "$F/System/$d"; cp "$W/xnu/osfmk/$d/cpu_capabilities.h" "$F/$d/"; cp "$W/xnu/osfmk/$d/cpu_capabilities.h" "$F/System/$d/"; done
# availability: the macros of the open headers expand to attributes the open tree cannot resolve; empty ones, ahead of the tree's headers (as dyld/tools/sdk/build-dyld.sh does)
A="$O/avail"; rm -rf "$A"; mkdir -p "$A/os"
for h in Availability.h AvailabilityMacros.h AvailabilityInternal.h os/availability.h; do
	{ echo "#include_next <$h>"; for m in SPI_AVAILABLE SPI_DEPRECATED API_AVAILABLE API_UNAVAILABLE API_DEPRECATED API_DEPRECATED_WITH_REPLACEMENT __OSX_DEPRECATED __OSX_AVAILABLE __OSX_AVAILABLE_STARTING __OSX_AVAILABLE_BUT_DEPRECATED __OSX_AVAILABLE_BUT_DEPRECATED_MSG __API_AVAILABLE __API_UNAVAILABLE __API_DEPRECATED __API_DEPRECATED_WITH_REPLACEMENT __API_AVAILABLE_BEGIN __API_AVAILABLE_END __API_DEPRECATED_BEGIN __API_DEPRECATED_END __API_UNAVAILABLE_BEGIN __API_UNAVAILABLE_END __SPI_AVAILABLE __SPI_DEPRECATED __SPI_DEPRECATED_WITH_REPLACEMENT __OS_AVAILABILITY; do printf '#undef %s\n#define %s(...)\n' $m $m; done; echo "#undef __OSX_UNAVAILABLE"; echo "#define __OSX_UNAVAILABLE"; } > "$A/$h"
done
echo "/* private availability macros: nothing of them is used */" > "$A/AvailabilityInternalPrivate.h"

# the Mach interfaces as libsyscall sees them (mach_port_construct ...), ahead of the tree's headers
for d in mach_port task vm_map mach_host; do
	cc -E -x c -undef -D__MIGCOM__ -DKERNEL_USER=1 -DLIBSYSCALL_INTERFACE=1 -DMACH_KERNEL_PRIVATE=0 -nostdinc -I"$I" -I"$W/xnu/osfmk" "$W/xnu/osfmk/mach/$d.defs" 2>/dev/null | "$MIG" -header "$A/mach_$d.h" -user /dev/null -server /dev/null -sheader /dev/null >/dev/null 2>&1 && { mkdir -p "$A/mach"; mv "$A/mach_$d.h" "$A/mach/$d.h"; } || echo "mig failed: $d"
done

# MiG: the server of config.defs (the protocol SystemConfiguration.framework speaks)
mig() {	# defs name extra-flags
	"$CC" --target=x86_64-apple-macos12.0 -E -x c -P -D__MIGCOM__ $3 -nostdinc -isystem "$F" -isystem "$I" -I"$W/xnu/osfmk" "$1" > "$O/mig/$2.pp"
	"$MIG" -sheader "$O/mig/$2Server.h" -server "$O/mig/$2Server.c" -header "$O/mig/$2.h" -user "$O/mig/$2User.c" < "$O/mig/$2.pp"
}
mig "$U/SystemConfiguration.fproj/config.defs" config

DEFS="-DPRIVATE=1 -DUSING_PUBLIC_SDK=1 -DXNU_PLATFORM_MacOSX=1 -DEXCLUDE_VPN_TUNNEL_PLUGIN_FUNCTIONS=1 -D__APPLE_USE_RFC_3542=1"
CF="--target=x86_64-apple-macos14.0 $DEFS -nostdinc -isystem $H/compat-first -isystem $O/avail -isystem $RES -isystem $F -isystem $I -idirafter $R/../SDK/include -idirafter $R/../libsystem/src/libsystem/include -idirafter $W/sdk/stubs -I$O/mig -I$U/configd.tproj -I$U/SystemConfiguration.fproj -I$U/libSystemConfiguration -I$U/nwi -I$U/dnsinfo -I$U/common -I$U/Plugins/InterfaceNamer/Control -I$U/Plugins/IPMonitor/Control -I$U/config-agent-info -I$U/logging -I$U/IPMonitorControl -I$U/CategoryManager -I$U/Plugins/common -I$U/Plugins/InterfaceNamer -I$U/Plugins/IPMonitor -I$U/Plugins/KernelEventMonitor -I$U/Plugins/PreferencesMonitor -include $H/compat/prelude.h -fblocks -O1 -fno-stack-protector -Wno-everything -Werror=implicit-function-declaration -ferror-limit=40"
fail=0
cc_one() {	# source target-name extra-flags (each plug-in names its log handle, as the Xcode targets do)
	lh=""; case "$2" in IPMonitor|InterfaceNamer|KernelEventMonitor|PreferencesMonitor) lh="-DSC_LOG_HANDLE=__log_$2";; esac
	case "$1" in *.m) arc=-fobjc-arc; grep -qE "[[:space:]]release\]|\[super dealloc\]|autorelease\]" "$1" && arc=-fno-objc-arc; lang="-x objective-c $arc -fobjc-runtime=macosx-14.0 -isystem $O/ravyn";; *) lang="-x c -std=gnu11";; esac
	o="$O/o/$2-$(basename "$1" | tr . _).o"
	if ! "$CC" $CF $lang $lh $3 -c "$1" -o "$o" 2>"$o.log"; then fail=$((fail+1)); echo "FAILED ${1#$R/}: $(grep -m1 error: "$o.log" | sed 's|.*error: ||')"; fi
}
[ -d "$W/sdk/ravyn" ] && { cp -R "$W/sdk/ravyn" "$O/ravyn" 2>/dev/null || true
	grep -rl "typedef float CGFloat;" "$O/ravyn" | while read f; do sed -i.bak "s/typedef float CGFloat;/typedef double CGFloat;/" "$f"; rm -f "$f.bak"; done
	sed -i.bak "s/typedef enum NSComparisonResult {/typedef enum NSComparisonResult : long {/" "$O/ravyn/Foundation/NSObject.h"; rm -f "$O/ravyn/Foundation/NSObject.h.bak"; }

# the daemon
for f in "$O/mig/configServer.c" $(ls "$U"/configd.tproj/*.c "$U"/configd.tproj/configd.m); do cc_one "$f" configd; done
P="$U/Plugins"
for f in ip_plugin.c ifutil.c dns-configuration.c set-hostname.c nat64-configuration.c proxy-configuration.c smb-configuration.c configAgent.m dnsAgent.m proxyAgent.m agent-monitor.m controller.m; do x=""; [ $f = ip_plugin.c ] && x="-include vpn_status.h"; cc_one "$P/IPMonitor/$f" IPMonitor "$x"; done
for f in "$U"/dnsinfo/dnsinfo_create.c "$U"/dnsinfo/dnsinfo_flatfile.c "$U"/dnsinfo/dnsinfo_server.c "$U"/nwi/network_information_server.c "$U"/libSystemConfiguration/libSystemConfiguration_server.c "$U"/IPMonitorControl/IPMonitorControlServer.c; do cc_one "$f" IPMonitor; done
for f in "$P"/KernelEventMonitor/eventmon.c "$P"/KernelEventMonitor/ev_*.c; do cc_one "$f" KernelEventMonitor; done
for f in "$P"/InterfaceNamer/ifnamer.c "$P"/InterfaceNamer/NetworkInterfaceUtil.c; do cc_one "$f" InterfaceNamer; done
for f in "$P"/PreferencesMonitor/prefsmon.c "$P"/PreferencesMonitor/prefsmon_log.c "$P"/PreferencesMonitor/preboot.m "$U"/CategoryManager/CategoryManagerServer.c "$U"/CategoryManager/CategoryManagerCommon.c; do cc_one "$f" PreferencesMonitor; done
for f in "$P"/LinkConfiguration/linkconfig.c "$P"/common/WiFiUtil.m "$P"/Common/WiFiUtil.m "$P"/QoSMarking/qos-marking.m; do [ -f "$f" ] && cc_one "$f" plugin; done
cc_one "$P"/IPMonitor/Control/IPMonitorControlPrefs.c IPMonitor; cc_one "$P"/InterfaceNamer/Control/InterfaceNamerControlPrefs.c InterfaceNamer; cc_one "$U"/SystemConfiguration.fproj/scprefs_observer.c IPMonitor
# IPConfiguration.bundle (the bootp project, upstream/bootp): a plug-in configd loads from disk
B="$R/upstream/bootp"; ipc=""
mig "$B/bootplib/ipconfig.defs" ipconfig
for f in report_symptoms.c arp_session.c bootp_session.c dhcp.c FDSet.c ipconfigd.c wireless.c IPConfigurationAgentUtil.c linklocal.c CGA.c manual.c server.c timer.c failover.c DHCPLease.c HostUUID.c ifutil.c rtutil.c sysconfig.c rtadv.c stf.c manual_v6.c DHCPv6Client.c ICMPv6Socket.c DHCPv6Socket.c linklocal_v6.c IPv6AWDReport.m DHCPDUIDIAID.c RTADVSocket.c PvDInfoContext.c; do ipc="$ipc $B/IPConfiguration.bproj/$f"; done
for f in arp bpflib bsdplib cfutil dhcp_options dhcplib RouterAdvertisement udp_transmit DNSNameList dynarray host_identifier hostlist in_cksum inetroute interfaces ioregpath macnc_options nbimages nbsp netinfo NICache IPConfigurationControlPrefs IPv6Socket ptrlist subnets util IPv4ClasslessRoute IPConfigurationLog DHCPDUID DHCPv6 DHCPv6Options DNSEncryptedServers; do ipc="$ipc $B/bootplib/$f.c"; done
for f in "$O/mig/ipconfigServer.c" $ipc; do cc_one "$f" IPConfiguration "-DSC_LOG_HANDLE=IPConfigLogGetHandle -I$B/bootplib -I$B/IPConfiguration.bproj -I$B/IPConfiguration_framework -I$B/IPConfigurationHelper"; done
echo "failed: $fail"
[ "$fail" = 0 ] && [ -z "$SURVEY" ] || exit $fail

# link: one text stub (install name only) per library; every symbol is looked up at run time (flat namespace)
stub() {	# name install-name
	printf -- "--- !tapi-tbd\ntbd-version:     4\ntargets:         [ x86_64-macos ]\ninstall-name:    '%s'\ncurrent-version: 1\nexports:\n  - targets:         [ x86_64-macos ]\n    symbols:         []\n...\n" "$2" > "$O/$1.tbd"; LIBS="$LIBS $O/$1.tbd"
}
LIBS=""
stub libobjc /usr/lib/libobjc.A.dylib
stub libbsm /usr/lib/libbsm.0.dylib
for f in CoreFoundation:A Foundation:C IOKit:A SystemConfiguration:A Security:A Network:A CoreServices:A DiskArbitration:A; do n=${f%:*}; stub $n "/System/Library/Frameworks/$n.framework/Versions/${f#*:}/$n"; done
stub libMobileGestalt /usr/lib/libMobileGestalt.dylib
stub SymptomReporter /System/Library/PrivateFrameworks/SymptomReporter.framework/Versions/A/SymptomReporter
stub NetworkExtension /System/Library/Frameworks/NetworkExtension.framework/Versions/A/NetworkExtension
stub CoreWiFi /System/Library/PrivateFrameworks/CoreWiFi.framework/Versions/A/CoreWiFi
stub DiskManagement /System/Library/PrivateFrameworks/DiskManagement.framework/Versions/A/DiskManagement
printf -- "--- !tapi-tbd\ntbd-version: 4\ntargets: [ x86_64-macos ]\ninstall-name: '/usr/lib/libSystem.B.dylib'\nexports:\n  - targets: [ x86_64-macos ]\n    symbols: [ dyld_stub_binder ]\n...\n" > "$O/libSystem.tbd"
"$LD" -arch x86_64 -platform_version macos 14.0 14.0 -undefined dynamic_lookup -e _main -o "$O/configd" $(ls "$O"/o/*.o | grep -v /o/IPConfiguration-) "$O/libSystem.tbd" $LIBS
echo "built $O/configd"
C="$O/SystemConfiguration/IPConfiguration.bundle/Contents"; mkdir -p "$C/MacOS"
"$LD" -arch x86_64 -platform_version macos 14.0 14.0 -undefined dynamic_lookup -bundle -o "$C/MacOS/IPConfiguration" "$O"/o/IPConfiguration-*.o "$O/libSystem.tbd" $LIBS
echo "built IPConfiguration.bundle"
"$CC" $CF -x c -std=gnu11 -c "$H/symcheck.c" -o "$O/symcheck.o.check" 2>/dev/null && "$LD" -arch x86_64 -platform_version macos 14.0 14.0 -undefined dynamic_lookup -e _main -o "$O/symcheck" "$O/symcheck.o.check" "$O/libSystem.tbd" $LIBS
${NM:-/usr/local/llvm21/bin/llvm-nm} -u --format=just-symbols "$O/configd" "$C/MacOS/IPConfiguration" | grep -v ":$" | sort -u | grep -v "^$" > "$O/undefined.txt"
python3 "$H/bundles.py" "$O/SystemConfiguration" >/dev/null
# the templates of a new network service: SystemConfiguration.framework reads them from <framework>/Resources
mkdir -p "$O/SystemConfiguration.framework-Resources"; cp "$U/SystemConfiguration.fproj/NetworkConfiguration.plist" "$O/SystemConfiguration.framework-Resources/"
