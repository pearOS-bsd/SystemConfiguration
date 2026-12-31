# SystemConfiguration (pearOS BSD)

SystemConfiguration.framework and the `configd` daemon (network configuration), both built from Apple's open source (configd-1405.120.5, APSL 2.0,
`upstream/configd`, unmodified).

* `configd/` — the daemon, its plug-ins and IPConfiguration (`configd/README.md`).  `configd/headers.sh` is the header tree it shares with the framework.
* `framework/` — the framework as a Mach-O, built on FreeBSD: all 1125 exports of macOS 26.7.2.
  `sh framework/build.sh [OUTDIR]`.  `framework/src` is our code (BSD-2-Clause): constants and VPN entry points the open source does not contain, and the
  default computer and local host names of macOS 26.
* `framework/test/run.sh` — one program run with the Mac's framework and with ours, outputs compared (also `scutil` and `networksetup`).

* `SCHelper` (privileged writes of preferences) is built by `framework/build.sh`; `framework/test/helper.sh` compares it both ways on a Mac.
* `get-network-info` is Swift and is built on macOS (`framework/get-network-info.sh`, compared with Apple's by `framework/test/gni.sh`); `get-mobility-info`
  is Apple's script.

Not built: the PPPController, EAPOL and captive network plug-ins (other Apple projects), so VPN, PPP and 802.1X do not work.
