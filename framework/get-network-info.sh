#!/bin/sh
# Apple's get-network-info (upstream/configd/get-network-info, APSL 2.0, unmodified), the program in the Resources of SystemConfiguration.framework.  Swift: built on
# macOS with the Command Line Tools or Xcode (CI publishes it; pearOS has no Swift compiler to build it on).  Apple links ArgumentParserInternal, its own copy of
# swift-argument-parser (Apache 2.0) with no published interface: the public one is built here, at a pinned tag, under that module name, and linked in.
#   sh framework/get-network-info.sh OUTDIR
set -e
R="$(cd "$(dirname "$0")/.." && pwd)"; O="$(mkdir -p "${1:?output directory}" && cd "$1" && pwd)"
TAG=1.6.1; T="x86_64-apple-macos14.0"
[ -d "$O/swift-argument-parser" ] || git clone -q --depth 1 -b $TAG https://github.com/apple/swift-argument-parser "$O/swift-argument-parser"
A="$O/swift-argument-parser/Sources"
xcrun swiftc -target $T -O -whole-module-optimization -parse-as-library -emit-object -module-name ArgumentParserToolInfo -emit-module -emit-module-path "$O/ArgumentParserToolInfo.swiftmodule" \
	-o "$O/toolinfo.o" $(find "$A/ArgumentParserToolInfo" -name '*.swift')
xcrun swiftc -target $T -O -whole-module-optimization -parse-as-library -emit-object -module-name ArgumentParserInternal -emit-module -emit-module-path "$O/ArgumentParserInternal.swiftmodule" \
	-I "$O" -o "$O/parser.o" $(find "$A/ArgumentParser" -name '*.swift')
xcrun swiftc -target $T -O -parse-as-library -swift-version 5 -module-name get_network_info -I "$O" -o "$O/get-network-info" "$R"/upstream/configd/get-network-info/*.swift "$O/parser.o" "$O/toolinfo.o"
codesign -f -s - "$O/get-network-info"
echo "built $O/get-network-info"
