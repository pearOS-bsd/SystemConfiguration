# Provenance — what was taken from other projects

Everything under `upstream/` is unmodified source of other open projects, copied for study and as the starting point of our implementation.  Each folder keeps the licence files it came with.  Our own changes are made outside `upstream/` (or marked in the file).  Sources only: binary files and files over 1 MB were left out.

| folder | origin | commit | licence | files |
|---|---|---|---|---|
| `upstream/configd` | apple-oss-distributions/configd, tag `configd-1405.120.5` | `f6245c3` | APSL 2.0 | see below |
| `upstream/bootp` | apple-oss-distributions/bootp, tag `bootp-534.120.2`: `bootplib`, `IPConfiguration.bproj`, the headers of `IPConfiguration_framework` and `IPConfigurationHelper` (macOS 26.7.2 ships bootp-534.160.2) | `2502979` | APSL 2.0 | unmodified |
| `upstream/ravynos-SystemConfiguration` | ravynsoft/ravynos Frameworks/SystemConfiguration | `60aa4ff4` | MIT (Cocotron) | 138 (2224 KB) |

`upstream/configd` was refreshed on 2026-12-23 to the newest tag of apple-oss-distributions/configd, `configd-1405.120.5` (commit `f6245c30f907567887bd7b4e1639dc3f3edea4f7`).  macOS 26.7.2 ships `configd-1405.160.3.702.2` (`@(#)PROGRAM:configd PROJECT:configd-1405.160.3.702.2`, read from `/usr/libexec/configd` on the Mac VM), so the open source lags by 40 minor versions plus the closed branch of Apple (".702.2"); the differences are to be found with the Mac's binaries (docs development/CONFIGD.md).  Not copied: image files (`*.tiff`, `*.png`, `*.jpg`).  Files are unmodified.
