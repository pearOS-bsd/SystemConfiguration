#!/usr/bin/env python3
# The bundle directories of configd's plug-ins (/System/Library/SystemConfiguration/NAME.bundle/Contents/Info.plist), from the Info.plist of each plug-in of the
# upstream source; the Xcode variables are filled as Apple's build does.  usage: bundles.py DESTDIR
import os, sys

here = os.path.dirname(os.path.abspath(__file__))
dest = sys.argv[1]
for name in ("IPMonitor", "InterfaceNamer", "KernelEventMonitor", "LinkConfiguration", "PreferencesMonitor", "QoSMarking", "IPConfiguration"):
    src = os.path.join(here, "..", "upstream", "configd", "Plugins", name, "Info.plist")
    if name == "IPConfiguration":    # of the bootp project; not built in: build.sh puts its executable beside
        src = os.path.join(here, "..", "upstream", "bootp", "IPConfiguration.bproj", "Info.plist")
    text = open(src).read()
    for var in ("$(PRODUCT_BUNDLE_IDENTIFIER)", "${PRODUCT_BUNDLE_IDENTIFIER}"):
        text = text.replace(var, "com.apple.SystemConfiguration." + name)
    for var in ("$(EXECUTABLE_NAME)", "${EXECUTABLE_NAME}", "$(PRODUCT_NAME)", "${PRODUCT_NAME}"):
        text = text.replace(var, name)
    out = os.path.join(dest, name + ".bundle", "Contents")
    os.makedirs(out, exist_ok=True)
    open(os.path.join(out, "Info.plist"), "w").write(text)
    print(out)
