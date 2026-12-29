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

. "$H/headers.sh"

# MiG: the server of config.defs (the protocol SystemConfiguration.framework speaks)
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
