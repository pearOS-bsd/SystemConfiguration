#!/bin/sh
# sudo sh framework/test/helper.sh FRAMEWORK_PARENT [OUTDIR]     on a Mac: SCHelper both ways.  An ordinary user (the one who ran sudo) writes a root-owned
# preferences file through the helper: Apple's client and ours against Apple's SCHelper, then, where launchd lets the system job be replaced (SIP off), both
# against ours.  All four must answer the same.
H="$(cd "$(dirname "$0")" && pwd)"; FW="$(cd "${1:?directory of SystemConfiguration.framework}" && pwd)"; O="${2:-$FW/helper}"; U="${SUDO_USER:?run with sudo from an ordinary user}"
D=/private/var/tmp/pear-schelper; rm -rf "$D"; mkdir -p "$D" "$O"; O="$(cd "$O" && pwd)"; cp -R "$FW/SystemConfiguration.framework" "$D/"; chmod -R a+rX "$D"
codesign -f -s - "$D/SystemConfiguration.framework/Versions/A/Helpers/SCHelper" "$D/SystemConfiguration.framework/Versions/A/SystemConfiguration" 2>/dev/null
clang -arch x86_64 -w -o "$D/helpertest" "$H/helpertest.c" -framework CoreFoundation -framework SystemConfiguration || exit 1
codesign -f -s - --entitlements "$H/helpertest.entitlements" "$D/helpertest" || exit 1
# the write-access entitlement is restricted: a Mac that enforces that (GitHub runners) kills an ad hoc signed program that claims it, and nothing can be compared
e=0; sudo -u "$U" "$D/helpertest" read > /dev/null 2>&1 || e=$?
[ $e != 137 ] || { echo "SKIPPED: this Mac does not run an ad hoc signed program with the SCPreferences-write-access entitlement"; exit 0; }
P=/Library/Preferences/SystemConfiguration/pear-helpertest.plist; APPLE=/System/Library/LaunchDaemons/com.apple.SCHelper.plist; OURS=org.pearos.SCHelper.test
client() {	# output-file environment...
	out=$1; shift
	{ sudo -u "$U" "$@" "$D/helpertest" write; sudo -u "$U" "$@" "$D/helpertest" read; sudo -u "$U" "$@" "$D/helpertest" write denied.plist; stat -f "%Su %Sg %Sp" "$P"; plutil -p "$P"; } > "$O/$out" 2>&1
	rm -f "$P"
}
client apple-apple env
client ours-apple env DYLD_FRAMEWORK_PATH="$D"
bad=0
grep -q "value: written" "$O/apple-apple" || { echo "Apple's client with Apple's helper did not write: $(cat "$O/apple-apple")"; bad=1; }
compare() { if cmp -s "$O/apple-apple" "$O/$1"; then echo "$1: same as Apple/Apple"; else echo "$1: DIFFERS"; diff "$O/apple-apple" "$O/$1"; bad=1; fi; }
compare ours-apple
cp "$APPLE" "$D/sch.plist"
plutil -replace Label -string $OURS "$D/sch.plist"
plutil -replace Program -string "$D/SystemConfiguration.framework/Versions/A/Helpers/SCHelper" "$D/sch.plist"
plutil -insert EnvironmentVariables -json "{\"DYLD_FRAMEWORK_PATH\":\"$D\"}" "$D/sch.plist"
chown root:wheel "$D/sch.plist"
killall SCHelper 2>/dev/null
if launchctl bootout system/com.apple.SCHelper; then
	trap 'launchctl bootout system/$OURS 2>/dev/null; killall SCHelper 2>/dev/null; launchctl bootstrap system "$APPLE"' EXIT
	if launchctl bootstrap system "$D/sch.plist"; then
		client apple-ours env; compare apple-ours
		client ours-ours env DYLD_FRAMEWORK_PATH="$D"; compare ours-ours
		launchctl print system/$OURS | grep -q "runs = [1-9]" || { echo "our helper never ran"; bad=1; }
	else echo "our helper's job was not accepted"; bad=1; fi
else
	echo "apple-ours, ours-ours: skipped (the system does not let Apple's job be replaced)"
fi
exit $bad
