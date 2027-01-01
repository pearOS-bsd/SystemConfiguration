#!/bin/sh
# Apple's SystemConfiguration.framework (upstream/configd, APSL 2.0, unmodified) as a Mach-O framework, built on FreeBSD without a Mac, against the same header
# tree as configd (configd/headers.sh).  The sources are those of the macOS target SystemConfiguration.framework of configd.xcodeproj.
#   sh framework/build.sh [OUTDIR]     SDK_WORK (default /root/oss), IOKIT = the IOKit repository;  SURVEY=1 compiles and reports, without linking
# Output: OUTDIR/SystemConfiguration.framework (Versions/A with the dylib and Resources), OUTDIR/missing.txt (names of the Mac's framework that are not defined).
set -e
F_="$(cd "$(dirname "$0")" && pwd)"; R="$F_/.."; H="$R/configd"; U="$R/upstream/configd"; O="$(mkdir -p "${1:-$F_/out}" && cd "${1:-$F_/out}" && pwd)"
W="${SDK_WORK:-/root/oss}"; IOKIT="${IOKIT:-$R/../IOKit}"
I="$W/sdk/usr/include"
RES=$(ls -d /usr/local/llvm*/lib/clang/*/include 2>/dev/null | tail -1); LD=$(ls /usr/local/llvm*/bin/ld64.lld 2>/dev/null | tail -1); CC="${CC:-/usr/local/llvm21/bin/clang}"
NM="${NM:-${LD%ld64.lld}llvm-nm}"
MIG="$W/build/mig/migcom"
for f in "$U/SystemConfiguration.fproj/SCD.c" "$MIG" "$I/mach/mach.h"; do [ -e "$f" ] || { echo "missing: $f" >&2; exit 1; }; done
for p in IOStorageFamily Libnotify launchd mDNSResponder libresolv IONetworkingFamily IOSerialFamily ppp; do [ -d "$W/$p" ] || git clone -q --depth 1 "https://github.com/apple-oss-distributions/$p" "$W/$p"; done

. "$H/headers.sh"
# a header tree without extend-sdk.sh (dyld/tools/sdk) has no CrashReporterClient.h: the messages are dropped
[ -f "$I/CrashReporterClient.h" ] || printf '#define CRSetCrashLogMessage(m) ((void)(m))\n#define CRSetCrashLogMessage2(m) ((void)(m))\n#define CRGetCrashLogMessage() ((const char *)0)\n' > "$F/CrashReporterClient.h"
# the SDK's spawn.h is pthread's (dyld/tools/sdk flattens them into one): the one of libsyscall declares posix_spawn
cp "$W/xnu/libsyscall/wrappers/spawn/spawn.h" "$F/spawn.h"
mkdir -p "$F/IOKit/serial" "$F/IOKit/storage"; cp "$W"/IOStorageFamily/*.h "$F/IOKit/storage/"; cp "$(find "$W/IOSerialFamily/" -name IOSerialKeys.h | head -1)" "$F/IOKit/serial/"

# the client side of the three Mach interfaces the framework speaks
S="$U/SystemConfiguration.fproj"
mig "$S/config.defs" config
mig "$S/helper/helper.defs" helper
mig "$S/pppcontroller.defs" pppcontroller

DEFS="-DPRIVATE=1 -DUSING_PUBLIC_SDK=1 -DXNU_PLATFORM_MacOSX=1 -DEXCLUDE_VPN_TUNNEL_PLUGIN_FUNCTIONS=1 -D__APPLE_USE_RFC_3542=1"
CF="--target=x86_64-apple-macosx14.0 $DEFS -nostdinc -I$F_/compat -isystem $H/compat-first -isystem $O/avail -isystem $RES -isystem $F -isystem $I -idirafter $R/../SDK/include -idirafter $R/../libsystem/src/libsystem/include -idirafter $W/sdk/stubs -I$O/mig -I$S -I$S/helper -I$U/libSystemConfiguration -I$U/nwi -I$U/dnsinfo -I$U/common -I$U/IPMonitorControl -I$U/CategoryManager -I$U/Plugins/common -I$U/Plugins/IPMonitor/Control -I$U/Plugins/InterfaceNamer/Control -I$U/logging -include $H/compat/prelude.h -include $F_/compat/prelude.h -I$F/ppp -I$W/launchd/liblaunch -fblocks -O1 -fPIC -fno-stack-protector -Wno-everything -Werror=implicit-function-declaration -ferror-limit=40"
fail=0
cc_one() {
	o="$O/o/$(basename "$1" | tr . _).o"
	if ! "$CC" $CF -x c -std=gnu11 $2 -c "$1" -o "$o" 2>"$o.log"; then fail=$((fail+1)); echo "FAILED ${1#$R/}: $(grep -m1 error: "$o.log" | sed 's|.*error: ||')"; fi
}
SRC="SCSchemaDefinitions SCD SCDKeys SCDPrivate SCDPlugin CaptiveNetwork SCDCache SCDOpen SCDList SCDAdd SCDGet SCControlPrefs SCDSet SCDRemove SCDNotify
SCDNotifierSetKeys SCDNotifierAdd SCDNotifierRemove SCNetworkConfigurationPrivate SCDNotifierGetChanges SCDNotifierWait SCDNotifierInformViaCallback
SCDNotifierInformViaFD SCDNotifierCancel SCDSnapshot SCP SCPOpen SCPLock SCPUnlock SCPList SCPGet SCPAdd SCPSet SCPRemove SCPCommit SCPApply SCPPath
SCDConsoleUser SCDHostName SCLocation SCNetwork SCNetworkSettingsManager SCNetworkConnection SCNetworkConnectionPrivate SCNetworkReachability SCProxies DHCP
LinkConfiguration VLANConfiguration SCPreferencesPathKey SCNetworkConfigurationInternal SCNetworkCategoryManager SCNetworkInterface SCNetworkProtocol
SCNetworkService SCNetworkInterfaceProvider SCValidation SCNetworkSet SCNetworkMigration BondConfiguration BridgeConfiguration SCPreferencesKeychainPrivate
SCNetworkSignature VPNConfiguration SCNetworkCategory VPNTunnel scprefs_observer VPNService VPNAppLayer"
for n in $SRC; do x=""; case $n in SCPreferencesKeychainPrivate|SCNetworkConnection) x="-include $F_/compat/keychain_decl.h";;
	SCDHostName) x="-DSCDynamicStoreCopyComputerName=upstream_SCDynamicStoreCopyComputerName -DSCDynamicStoreCopyLocalHostName=upstream_SCDynamicStoreCopyLocalHostName";; esac; cc_one "$S/$n.c" "$x"; done
for f in "$S/helper/SCHelper_client.c" "$U/CategoryManager/CategoryManager.c" "$U/CategoryManager/CategoryManagerCommon.c" "$U/IPMonitorControl/IPMonitorControl.c" "$O/mig/configUser.c" "$O/mig/helperUser.c" "$O/mig/pppcontrollerUser.c"; do cc_one "$f"; done
for f in "$F_"/src/*.c; do [ -f "$f" ] && cc_one "$f"; done
echo "failed: $fail"
[ "$fail" = 0 ] && [ -z "$SURVEY" ] || exit $fail

# exports: the names of the Mac's framework (mac-exports-26.7.2.txt) that are defined here; nothing else is exported, no stubs
$NM --defined-only --extern-only --format=just-symbols "$O"/o/*.o | grep '^_' | LC_ALL=C sort -u > "$O/defined.txt"
LC_ALL=C comm -12 "$F_/mac-exports-26.7.2.txt" "$O/defined.txt" > "$O/exports.txt"
LC_ALL=C comm -23 "$F_/mac-exports-26.7.2.txt" "$O/defined.txt" > "$O/missing.txt"
echo "exports of the Mac: $(wc -l < "$F_/mac-exports-26.7.2.txt" | tr -d ' '), defined here: $(wc -l < "$O/exports.txt" | tr -d ' '), missing: $(wc -l < "$O/missing.txt" | tr -d ' ')"

V="$O/SystemConfiguration.framework/Versions/A"; rm -rf "$O/SystemConfiguration.framework"; mkdir -p "$V/Resources/en.lproj" "$O/fw"
LIBS=""
stub() {	# name install-name
	printf -- "--- !tapi-tbd\ntbd-version:     4\ntargets:         [ x86_64-macos ]\ninstall-name:    '%s'\ncurrent-version: 1\nexports:\n  - targets:         [ x86_64-macos ]\n    symbols:         []\n...\n" "$2" > "$O/fw/$1.tbd"; LIBS="$LIBS $O/fw/$1.tbd"
}
stub CoreFoundation /System/Library/Frameworks/CoreFoundation.framework/Versions/A/CoreFoundation
stub IOKit /System/Library/Frameworks/IOKit.framework/Versions/A/IOKit
stub Security /System/Library/Frameworks/Security.framework/Versions/A/Security
stub Network /System/Library/Frameworks/Network.framework/Versions/A/Network	# nw_*, copyconninfo (CFNetwork/network)
stub libbsm /usr/lib/libbsm.0.dylib
printf -- "--- !tapi-tbd\ntbd-version: 4\ntargets: [ x86_64-macos ]\ninstall-name: '/usr/lib/libSystem.B.dylib'\nexports:\n  - targets: [ x86_64-macos ]\n    symbols: [ dyld_stub_binder ]\n...\n" > "$O/fw/libSystem.tbd"
"$LD" -arch x86_64 -platform_version macos 14.0 14.0 -dylib -install_name /System/Library/Frameworks/SystemConfiguration.framework/Versions/A/SystemConfiguration \
	-compatibility_version 1 -current_version 1405.120.5 -undefined dynamic_lookup -exported_symbols_list "$O/exports.txt" -o "$V/SystemConfiguration" "$O"/o/*.o "$O/fw/libSystem.tbd" $LIBS
# Resources: the localized names (NetworkInterface.strings: "Ethernet"), the templates of a new network service, Info.plist
cp "$S"/en.lproj/*.strings "$V/Resources/en.lproj/"; cp "$S/NetworkConfiguration.plist" "$V/Resources/"
# the diagnostic programs of the Mac's Resources: get-mobility-info is Apple's script; get-network-info is Swift, built on macOS by framework/get-network-info.sh
# (GNI = that program, when the caller has one)
install -m 755 "$U/get-mobility-info" "$V/Resources/get-mobility-info"
[ -z "${GNI:-}" ] || install -m 755 "$GNI" "$V/Resources/get-network-info"
sed -e 's/$(EXECUTABLE_NAME)\|${EXECUTABLE_NAME}\|$(PRODUCT_NAME)\|${PRODUCT_NAME}/SystemConfiguration/g' -e 's/$(PRODUCT_BUNDLE_IDENTIFIER)\|${PRODUCT_BUNDLE_IDENTIFIER}/com.apple.SystemConfiguration/g' "$S/Info.plist" > "$V/Resources/Info.plist"
# Helpers/SCHelper: the tool that writes preferences on behalf of programs that may not (com.apple.SystemConfiguration.helper, started on demand by
# the job com.apple.SCHelper.plist written below).  It uses the framework's private names, so it links the objects it needs from the framework just built.
mkdir -p "$O/helper" "$V/Helpers"
for f in "$S/helper/SCHelper_server.c" "$O/mig/helperServer.c"; do
	o="$O/helper/$(basename "$f" | tr . _).o"
	"$CC" $CF -x c -std=gnu11 -c "$f" -o "$o" 2>"$o.log" || { echo "FAILED ${f#$R/}: $(grep -m1 error: "$o.log" | sed 's|.*error: ||')"; exit 1; }
done
stub SystemConfiguration /System/Library/Frameworks/SystemConfiguration.framework/Versions/A/SystemConfiguration
"$LD" -arch x86_64 -platform_version macos 14.0 14.0 -undefined dynamic_lookup -e _main -o "$V/Helpers/SCHelper" "$O"/helper/*.o "$O/fw/libSystem.tbd" $LIBS
ln -s Versions/Current/Helpers "$O/SystemConfiguration.framework/Helpers"
# Apple's job of it; SCHELPER_PREFIX is the folder the framework is installed in (the Mac's: /System/Library/Frameworks)
sed "s|/System/Library/Frameworks/SystemConfiguration.framework|${SCHELPER_PREFIX:-/usr/local/lib/pear-systemconfiguration}/SystemConfiguration.framework|" "$S/helper/com.apple.SCHelper.plist" > "$O/com.apple.SCHelper.plist"
ln -s A "$O/SystemConfiguration.framework/Versions/Current"
ln -s Versions/Current/SystemConfiguration "$O/SystemConfiguration.framework/SystemConfiguration"
ln -s Versions/Current/Resources "$O/SystemConfiguration.framework/Resources"
echo "built $O/SystemConfiguration.framework"
