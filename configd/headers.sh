# The header tree of the configd project (the daemon and SystemConfiguration.framework are built against the same one), sourced by configd/build.sh and framework/build.sh.
# In: H (the configd folder), R (the repository), U (upstream/configd), W (dyld/tools/sdk tree), I, IOKIT, O (output), MIG.  Out: F (headers), A (availability), $O/mig, $O/o.
# the header tree: what the SDK of a Mac would give, gathered from the open sources
F="$O/hdr"; rm -rf "$F" "$O/o" "$O/mig"; mkdir -p "$F/SystemConfiguration" "$F/IOKit" "$F/DiskArbitration" "$F/dispatch" "$F/os" "$F/mach" "$F/servers" "$F/net" "$F/netinet" "$F/netinet6" "$F/sys" "$O/o" "$O/mig"
cp "$U"/SystemConfiguration.fproj/*.h "$F/SystemConfiguration/"
cp "$U"/nwi/*.h "$U"/dnsinfo/*.h "$F/"
cp -R "$W/xnu/iokit/IOKit/." "$F/IOKit/"; cp "$IOKIT"/upstream/IOKitUser/*.h "$F/IOKit/"
for d in pwr_mgt kext hid network usb ps; do s="$IOKIT/upstream/IOKitUser/$d.subproj"; [ -d "$s" ] && { mkdir -p "$F/IOKit/$d"; cp "$s"/*.h "$F/IOKit/$d/" 2>/dev/null || true; }; done
cp "$IOKIT"/upstream/DiskArbitration/DiskArbitration/*.h "$F/DiskArbitration/"
cp "$W"/libdispatch/private/*.h "$F/dispatch/"; cp "$W"/libdispatch/os/*.h "$W"/xnu/libkern/os/*.h "$F/os/"; cp "$W"/libplatform/private/os/*.h "$F/os/" 2>/dev/null || true; mkdir -p "$F/device"; cp "$W"/xnu/osfmk/device/*.h "$F/device/"
# the network headers of XNU with their private parts (-DPRIVATE): the dyld tree has the public halves
for d in net netinet netinet6 sys; do cp "$W"/xnu/bsd/$d/*.h "$F/$d/"; done
# rtadv.c, stf.c and manual_v6.c define KERNEL_PRIVATE around in6_var.h: the Mac's header is unifdef'd (nothing of it in in6_var.h), these are not
sed -i.bak "1s/^/#undef KERNEL_PRIVATE\n/" "$F/netinet6/in6_var.h"; rm -f "$F/netinet6/in6_var.h.bak"
cp -Rn "$W"/xnu/libsyscall/mach/mach/. "$F/mach/" 2>/dev/null || true; cp "$W"/xnu/osfmk/mach/notify.h "$F/mach/"
cp "$W"/launchd/liblaunch/bootstrap.h "$F/servers/"; cp "$W"/launchd/liblaunch/vproc*.h "$F/"
cp "$W"/Libnotify/notify.h "$W"/Libnotify/notify_keys.h "$W"/xnu/libsyscall/wrappers/libproc/libproc.h "$F/"
cp "$W"/mDNSResponder/mDNSShared/dns_sd.h "$W"/mDNSResponder/mDNSShared/dns_sd_private.h "$F/" 2>/dev/null || true
cp "$W"/Libinfo/gen.subproj/ifaddrs.h "$W"/Libinfo/lookup.subproj/netdb_async.h "$F/"; cp "$W"/libresolv/resolv.h "$F/"; mkdir -p "$F/arpa" "$F/firehose"; cp "$W"/libresolv/nameser.h "$F/arpa/"; cp "$W"/Libc/os/boot_mode_private.h "$F/os/"; cp "$W"/xnu/libkern/firehose/*.h "$F/firehose/"; true
mkdir -p "$F/System/kern" "$F/IOKit/network"; cp "$W"/xnu/osfmk/kern/cs_blobs.h "$F/System/kern/"
# IOKit/network/*: the headers of IONetworkingFamily are C++ for the kernel; user space only takes their registry names
for h in IONetworkController IONetworkInterface IONetworkStack IONetworkMedium IOEthernetInterface IOEthernetController; do
	s=$(find "$W/IONetworkingFamily/" -name "$h.h" | head -1); [ -n "$s" ] || continue
	{ echo "#pragma once"; grep -hE '^#define[[:space:]]+kIO[A-Za-z0-9_]+[[:space:]]+("|0x|[0-9]|kIO)' "$s"; sed -n '/^#ifdef KERNEL/q;/^enum/,/^};/p' "$s"; } > "$F/IOKit/network/$h.h"
done
mkdir -p "$F/ppp"; cp "$W"/ppp/Controller/PPPControllerPriv.h "$W"/ppp/Controller/ppp_msg.h "$W"/ppp/Controller/pppcontroller* "$F/ppp/"
cp -R "$H/compat/." "$F/"
# the commpage headers (assemble-sdk.sh leaves them to build-dyld.sh)
for d in machine i386; do mkdir -p "$F/$d" "$F/System/$d"; cp "$W/xnu/osfmk/$d/cpu_capabilities.h" "$F/$d/"; cp "$W/xnu/osfmk/$d/cpu_capabilities.h" "$F/System/$d/"; done
# availability: the macros of the open headers expand to attributes the open tree cannot resolve; empty ones, ahead of the tree's headers (as dyld/tools/sdk/build-dyld.sh does)
A="$O/avail"; rm -rf "$A"; mkdir -p "$A/os"
for h in Availability.h AvailabilityMacros.h AvailabilityInternal.h os/availability.h; do
	{ echo "#include_next <$h>"; for m in SPI_AVAILABLE SPI_DEPRECATED API_AVAILABLE API_UNAVAILABLE API_DEPRECATED API_DEPRECATED_WITH_REPLACEMENT __OSX_DEPRECATED __OSX_AVAILABLE __OSX_AVAILABLE_STARTING __OSX_AVAILABLE_BUT_DEPRECATED __OSX_AVAILABLE_BUT_DEPRECATED_MSG __API_AVAILABLE __API_UNAVAILABLE __API_DEPRECATED __API_DEPRECATED_WITH_REPLACEMENT __API_AVAILABLE_BEGIN __API_AVAILABLE_END __API_DEPRECATED_BEGIN __API_DEPRECATED_END __API_UNAVAILABLE_BEGIN __API_UNAVAILABLE_END __SPI_AVAILABLE __SPI_DEPRECATED __SPI_DEPRECATED_WITH_REPLACEMENT __OS_AVAILABILITY; do printf '#undef %s\n#define %s(...)\n' $m $m; done; echo "#undef __OSX_UNAVAILABLE"; echo "#define __OSX_UNAVAILABLE"; } > "$A/$h"
done
echo "/* private availability macros: nothing of them is used */" > "$A/AvailabilityInternalPrivate.h"

# the Mach interfaces as libsyscall sees them (mach_port_construct ...), ahead of the tree's headers
for d in mach_port task vm_map mach_host; do
	cc -E -x c -undef -D__MIGCOM__ -DKERNEL_USER=1 -DLIBSYSCALL_INTERFACE=1 -DMACH_KERNEL_PRIVATE=0 -nostdinc -I"$I" -I"$W/xnu/osfmk" "$W/xnu/osfmk/mach/$d.defs" 2>/dev/null | "$MIG" -header "$A/mach_$d.h" -user /dev/null -server /dev/null -sheader /dev/null >/dev/null 2>&1 && { mkdir -p "$A/mach"; mv "$A/mach_$d.h" "$A/mach/$d.h"; } || echo "mig failed: $d"
done

# MiG: client and server of a .defs file into $O/mig (CC is set by the caller)
mig() {	# defs name extra-flags
	"$CC" --target=x86_64-apple-macos12.0 -E -x c -P -D__MIGCOM__ $3 -nostdinc -isystem "$F" -isystem "$I" -I"$W/xnu/osfmk" "$1" > "$O/mig/$2.pp"
	"$MIG" -sheader "$O/mig/$2Server.h" -server "$O/mig/$2Server.c" -header "$O/mig/$2.h" -user "$O/mig/$2User.c" < "$O/mig/$2.pp"
}
