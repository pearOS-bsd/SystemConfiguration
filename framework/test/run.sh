#!/bin/sh
# sh framework/test/run.sh FRAMEWORK_PARENT [OUTDIR]     on a Mac (SIP off) or a pearOS system with the Mac's cache: the test program run with the system's
# SystemConfiguration.framework and with ours (FRAMEWORK_PARENT/SystemConfiguration.framework, DYLD_FRAMEWORK_PATH), section by section, and compared.
# SCTEST=program uses one built before (a pearOS system has no compiler).
H="$(cd "$(dirname "$0")" && pwd)"; FW="$(cd "${1:?directory of SystemConfiguration.framework}" && pwd)"; O="${2:-$FW/test}"; mkdir -p "$O"; O="$(cd "$O" && pwd)"
T="${SCTEST:-$O/sctest}"
[ -n "${SCTEST:-}" ] || clang -arch x86_64 -w -o "$T" "$H/sctest.c" -framework CoreFoundation -framework SystemConfiguration || exit 1
cd "$O" || exit 1
bad=0
for s in errors constants keys store prefs network reach connection vpn; do
	"$T" $s < "$H/../mac-exports-26.7.2.txt" > "$s.mac" 2> "$s.mac.err"; m=$?
	DYLD_FRAMEWORK_PATH="$FW" "$T" $s < "$H/../mac-exports-26.7.2.txt" > "$s.ours" 2> "$s.ours.err"; o=$?
	grep -q "$FW" "$s.ours.err" || { echo "$s: ours was not loaded (or died): $(tail -1 "$s.ours.err")"; bad=1; }
	n=$(diff "$s.mac" "$s.ours" | grep -c "^[<>]")
	echo "$s: $(wc -l < "$s.mac" | tr -d ' ') lines, $n differ, exit $m/$o"
	[ "$n" = 0 ] && [ "$m" = "$o" ] || bad=1
done
# Apple's own programs on ours, where the system allows DYLD variables for them (a Mac with SIP off)
if [ -x /usr/sbin/scutil ] && ! csrutil status 2>/dev/null | grep -q "status: enabled"; then
	i=0
	for c in "scutil --proxy" "scutil --get ComputerName" "scutil --get LocalHostName" "scutil -r 127.0.0.1" "scutil -r 1.1.1.1" "scutil -r apple.com" "scutil --nc list" "networksetup -listallhardwareports" "networksetup -listallnetworkservices" "networksetup -getinfo Ethernet" "networksetup -getdnsservers Ethernet" "networksetup -getwebproxy Ethernet" "networksetup -getcurrentlocation" "networksetup -listnetworkserviceorder" "networksetup -getMTU en0" "networksetup -getMedia en0"; do
		i=$((i+1)); set -- $c; p=/usr/sbin/$1; shift
		"$p" "$@" > "tool$i.mac" 2>&1; m=$?
		DYLD_FRAMEWORK_PATH="$FW" "$p" "$@" > "tool$i.ours" 2>&1; o=$?
		if cmp -s "tool$i.mac" "tool$i.ours" && [ "$m" = "$o" ]; then echo "$c: same ($(wc -l < tool$i.mac | tr -d ' ') lines)"; else echo "$c: DIFFERS ($m/$o)"; bad=1; fi
	done
fi
exit $bad
