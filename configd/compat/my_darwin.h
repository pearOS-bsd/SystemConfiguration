/* as bootp.xcodeproj writes it for a Darwin (open source) build: no Apple80211 */
#define NO_WIRELESS
/* WiFiAcknowledgeConnectionID stays outside the NO_WIRELESS guard in wireless.c: the few names it takes, with no interface to open */
#include <stddef.h>
#include <stdint.h>
typedef int Apple80211Err;
typedef void *Apple80211Ref;
typedef struct { uint32_t connectionId; } apple80211_protocol_cleanup_complete_t;
#define kA11NoErr 0
#define APPLE80211_IOC_PROTOCOL_CLEANUP_COMPLETE 0
#define my_Apple80211OpenInterface(ifname) ((void)(ifname), (Apple80211Ref)NULL)
#define Apple80211Set(wref, type, value, data, len) ((void)(wref), (void)(data), -1)
#define Apple80211Close(wref) ((void)(wref))
