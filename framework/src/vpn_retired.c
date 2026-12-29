/* VPNConfiguration.c and VPNTunnel.c of the open source are empty (the licence header only).  On macOS 26.7.2 the whole VPN plug-in interface is retired: every
 * VPNConfiguration* function returns a constant, and every VPNTunnel* function calls a
 * slot of the tunnel object it is given (read from the disassembly of the Mac's framework, x86_64: lldb di -n; the value in eax before ret, or the offset of the
 * jmp, and nothing else but the stack protector).  These do the same (BSD-2-Clause, ours; the vpn section of framework/test/sctest.c compares the answers).  The arguments are not looked at, as there. */
#include <CoreFoundation/CoreFoundation.h>
#include <stdarg.h>
int VPNConfigurationConnectionStart(void);
int VPNConfigurationConnectionStart(void) { return 0; }
int VPNConfigurationConnectionStop(void);
int VPNConfigurationConnectionStop(void) { return 0; }
int VPNConfigurationCopy(void);
int VPNConfigurationCopy(void) { return 0; }
int VPNConfigurationCopyAll(void);
int VPNConfigurationCopyAll(void) { return 0; }
int VPNConfigurationCopyAppRule(void);
int VPNConfigurationCopyAppRule(void) { return 0; }
int VPNConfigurationCopyAppRuleIDs(void);
int VPNConfigurationCopyAppRuleIDs(void) { return 0; }
int VPNConfigurationCopyCertificate(void);
int VPNConfigurationCopyCertificate(void) { return 0; }
int VPNConfigurationCopyIdentities(void);
int VPNConfigurationCopyIdentities(void) { return 0; }
int VPNConfigurationCopyLastConnectionError(void);
int VPNConfigurationCopyLastConnectionError(void) { return 0; }
int VPNConfigurationCopyPersistentData(void);
int VPNConfigurationCopyPersistentData(void) { return 0; }
int VPNConfigurationCopyVendorData(void);
int VPNConfigurationCopyVendorData(void) { return 0; }
int VPNConfigurationCreate(void);
int VPNConfigurationCreate(void) { return 0; }
int VPNConfigurationCreateWithOptions(void);
int VPNConfigurationCreateWithOptions(void) { return 0; }
int VPNConfigurationEnableVPNType(void);
int VPNConfigurationEnableVPNType(void) { return 1; }
int VPNConfigurationGetEnabled(void);
int VPNConfigurationGetEnabled(void) { return 0; }
int VPNConfigurationGetName(void);
int VPNConfigurationGetName(void) { return 0; }
int VPNConfigurationGetStatus(void);
int VPNConfigurationGetStatus(void) { return -1; }
int VPNConfigurationGetTunnelType(void);
int VPNConfigurationGetTunnelType(void) { return 1; }
int VPNConfigurationIsVPNTypeEnabled(void);
int VPNConfigurationIsVPNTypeEnabled(void) { return 1; }
int VPNConfigurationRemove(void);
int VPNConfigurationRemove(void) { return 0; }
int VPNConfigurationRemoveAppRule(void);
int VPNConfigurationRemoveAppRule(void) { return 0; }
int VPNConfigurationScheduleWithRunLoop(void);
int VPNConfigurationScheduleWithRunLoop(void) { return 0; }
int VPNConfigurationSendMessage(void);
int VPNConfigurationSendMessage(void) { return 0; }
int VPNConfigurationSet(void);
int VPNConfigurationSet(void) { return 0; }
int VPNConfigurationSetAppRule(void);
int VPNConfigurationSetAppRule(void) { return 0; }
int VPNConfigurationSetAuthorization(void);
int VPNConfigurationSetAuthorization(void) { return 0; }
int VPNConfigurationSetCallback(void);
int VPNConfigurationSetCallback(void) { return 0; }
int VPNConfigurationSetEnabled(void);
int VPNConfigurationSetEnabled(void) { return 0; }
int VPNConfigurationSetMessageCallback(void);
int VPNConfigurationSetMessageCallback(void) { return 0; }
int VPNConfigurationSetName(void);
int VPNConfigurationSetName(void) { return 0; }
int VPNConfigurationSetPersistentData(void);
int VPNConfigurationSetPersistentData(void) { return 0; }
int VPNConfigurationSetVendorData(void);
int VPNConfigurationSetVendorData(void) { return 0; }
int VPNConfigurationUnscheduleFromRunLoop(void);
int VPNConfigurationUnscheduleFromRunLoop(void) { return 0; }
int VPNConfigurationValidateCertificate(void);
int VPNConfigurationValidateCertificate(void) { return 3; }
int VPNCopyLastError(void);
int VPNCopyLastError(void) { return 0; }

/* VPNTunnel*: the plug-in's tunnel object starts with a table of functions; the call goes to its slot with the arguments unchanged */
typedef long (*slot_t)(void *, long, long, long, long);
#define SLOT(name, offset) long name(void *tunnel, long a, long b, long c, long d); \
	long name(void *tunnel, long a, long b, long c, long d) { return (*(slot_t *)((char *)tunnel + (offset)))(tunnel, a, b, c, d); }
SLOT(VPNTunnelSetStatus, 0x0)
SLOT(VPNTunnelSetPersistentData, 0x8)
SLOT(VPNTunnelCopyPersistentData, 0x10)
SLOT(VPNTunnelFetchCredentialComplete, 0x18)
SLOT(VPNTunnelAuthenticate, 0x20)
SLOT(VPNTunnelDisplayBanner, 0x28)
SLOT(VPNTunnelSetConfigurationEntities, 0x30)
SLOT(VPNTunnelSetTunnelSocket, 0x38)
SLOT(VPNTunnelCryptoEnable, 0x40)
SLOT(VPNTunnelCryptoDisable, 0x48)
SLOT(VPNTunnelCryptoAddConfigurations, 0x50)
SLOT(VPNTunnelCryptoRemoveConfigurations, 0x58)
SLOT(VPNTunnelCryptoGenerateIndex, 0x60)
SLOT(VPNTunnelCryptoStopDataTraffic, 0x68)
SLOT(VPNTunnelCryptoStartDataTraffic, 0x70)
SLOT(VPNTunnelClearConfiguration, 0x78)
SLOT(VPNTunnelIPCSendMessage, 0x80)
SLOT(VPNTunnelUpdatePlugin, 0x88)
SLOT(VPNTunnelEnvironmentEventComplete, 0x90)
SLOT(VPNTunnelCopySocketInfo, 0xa0)
SLOT(VPNTunnelCopySavedConfiguration, 0xa8)
SLOT(VPNTunnelCopySavedVendorData, 0xb0)
SLOT(VPNTunnelCopySavedConfigurationName, 0xb8)
SLOT(VPNTunnelIncrementDataSent, 0xc0)
SLOT(VPNTunnelIncrementDataReceived, 0xc8)

/* The one that does something: it formats the message and hands it to the tunnel's log callback (offset 0x98 of the tunnel object). */
void VPNTunnelLog(void *tunnel, int priority, CFStringRef format, ...);
void
VPNTunnelLog(void *tunnel, int priority, CFStringRef format, ...)
{
	va_list args;
	CFStringRef message;

	if (format == NULL) return;
	va_start(args, format);
	message = CFStringCreateWithFormatAndArguments(kCFAllocatorDefault, NULL, format, args);
	va_end(args);
	(*(void (**)(void *, int, CFStringRef))((char *)tunnel + 0x98))(tunnel, priority, message);
	CFRelease(message);
}
