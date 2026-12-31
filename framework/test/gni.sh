#!/bin/sh
# sudo sh framework/test/gni.sh GET_NETWORK_INFO [OUTDIR]     on a Mac: ours and Apple's with the same options; the files each collects and the commands each runs
# (its get-network-info.txt without the times) must be the same.  -P: no packet capture.
T="$(cd "$(dirname "${1:?our get-network-info}")" && pwd)/$(basename "$1")"; O="${2:-/tmp/gni-test}"
A=/System/Library/Frameworks/SystemConfiguration.framework/Versions/A/Resources/get-network-info
mkdir -p "$O/apple" "$O/ours"; O="$(cd "$O" && pwd)"
"$A" -c -P "$O/apple" > "$O/apple.log" 2>&1; m=$?
"$T" -c -P "$O/ours" > "$O/ours.log" 2>&1; o=$?
for s in apple ours; do
	ls "$O/$s" > "$O/$s.files"
	# each command once, without the time; paths of the output folder, temporary names, process ids and error texts differ between any two runs
	sed -e 's/^[0-9-]* [0-9:.]*: //' -e "s|$O/$s|DIR|g" "$O/$s/get-network-info.txt" 2>/dev/null | grep "^/" | sed -e 's/tmp-gni-output[^ ]*/TMP/g' > "$O/$s.commands"
done
bad=0
[ $m = $o ] || { echo "exit status: Apple $m, ours $o"; bad=1; }
for k in files commands; do
	if cmp -s "$O/apple.$k" "$O/ours.$k"; then echo "$k: same ($(wc -l < "$O/apple.$k" | tr -d ' '))"; else echo "$k: DIFFER"; diff "$O/apple.$k" "$O/ours.$k"; bad=1; fi
done
[ -s "$O/apple.files" ] || { echo "Apple's collected nothing"; bad=1; }
exit $bad
