# configd

The header tree comes from `configd/headers.sh`, shared with `framework/build.sh`.

Apple's `configd` (`upstream/configd`, tag `configd-1405.120.5`, APSL 2.0, unmodified) built as one Mach-O daemon with its built-in plug-ins: IPMonitor,
InterfaceNamer, KernelEventMonitor, LinkConfiguration, PreferencesMonitor, QoSMarking -- and with the IPConfiguration plug-in.

    sh build.sh OUTDIR      # FreeBSD; SDK_WORK (default /root/oss) = the header tree of dyld/tools/sdk

Needs the repositories `IOKit`, `SDK` and `libsystem` next to this one.  Output: `OUTDIR/configd`, the bundle directories
(`OUTDIR/SystemConfiguration`, for `/System/Library/SystemConfiguration`), `symcheck` + `undefined.txt` (`symcheck undefined.txt` on the target lists the names
no library there exports).  The launchd job is `launchd/com.apple.configd.plist`: the job of macOS 26.7.2 without the Mach names of plug-ins that are not
built (EAPOLController, PPPController, captive network support).  A declared name that no program serves makes its clients wait for ever.

`compat/` holds our declarations of the interfaces whose headers are not open (Network, NetworkExtension, CoreWiFi, DiskManagement, os_log ...); the code behind
them is in the frameworks dyld finds at run time.

## IPConfiguration

`IPConfiguration.bundle` is built from the `bootp` project (`upstream/bootp`) as for a Darwin build (`NO_WIRELESS`) and loaded by configd from
`/System/Library/SystemConfiguration`.  `OUTDIR/SystemConfiguration.framework-Resources/NetworkConfiguration.plist` belongs in the framework's `Resources`
(without it a new network service has no `ConfigMethod` and nothing is configured).  It needs `com.apple.PowerManagement.control` to answer (powerd).

## Tests

`tests/store.scutil` is a script for Apple's `scutil` (SCDynamicStore: get, set, add, remove, list, patterns, notifications); `tests/mac-store.txt` is what
macOS 26.7.2 answers.  On pearOS the output is the same except the time stamps of `n.changes`.
