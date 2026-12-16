#!/bin/sh
# inventory.sh: what the SystemConfiguration framework of this macOS exports, and how much of it has source in
# upstream/configd (apple-oss-distributions/configd).  Run on macOS.  BSD-2-Clause, pearOS.
# Output: counts, then the exports that no upstream source file mentions (closed or generated code).
lib=/System/Library/Frameworks/SystemConfiguration.framework/SystemConfiguration
src=upstream/configd/SystemConfiguration.fproj
out=${OUT:-out}; mkdir -p "$out"
dyld_info -exports "$lib" | awk '$1 ~ /^0x/ {print $2}' | sed 's/^_//' | sort -u > "$out/sc.exports"
: > "$out/sc.have"; : > "$out/sc.missing"
cat $src/*.c $src/*.h $src/*.m 2>/dev/null | grep -o -E '[A-Za-z_][A-Za-z0-9_]+' | sort -u > "$out/sc.words"
while read -r s; do
  if grep -qxF "$s" "$out/sc.words"; then echo "$s" >> "$out/sc.have"; else echo "$s" >> "$out/sc.missing"; fi
done < "$out/sc.exports"
echo "SystemConfiguration exports: $(wc -l < $out/sc.exports)"
echo "  named in upstream/configd/SystemConfiguration.fproj: $(wc -l < $out/sc.have)"
echo "  not named there: $(wc -l < $out/sc.missing)"
echo "other imports of configd (the daemon) from the system:"
for b in /usr/libexec/configd /usr/sbin/scutil; do [ -e $b ] && echo "  $b $(dyld_info -dependents $b 2>/dev/null | grep -c '/')" ; done
sed 's/^/  missing: /' "$out/sc.missing" | head -60
