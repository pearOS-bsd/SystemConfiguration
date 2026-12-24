/* The FSEventStream calls dns-configuration.c makes (CoreServices answers at run time; declarations of the public API). */
#pragma once
#include <CoreFoundation/CoreFoundation.h>
#include <dispatch/dispatch.h>
typedef struct __FSEventStream *FSEventStreamRef;
typedef const struct __FSEventStream *ConstFSEventStreamRef;
typedef uint32_t FSEventStreamCreateFlags, FSEventStreamEventFlags;
typedef uint64_t FSEventStreamEventId;
typedef struct { CFIndex version; void *info; CFAllocatorRetainCallBack retain; CFAllocatorReleaseCallBack release; CFAllocatorCopyDescriptionCallBack copyDescription; } FSEventStreamContext;
typedef void (*FSEventStreamCallback)(ConstFSEventStreamRef ref, void *info, size_t n, void *paths, const FSEventStreamEventFlags *flags, const FSEventStreamEventId *ids);
enum { kFSEventStreamCreateFlagUseCFTypes = 1, kFSEventStreamCreateFlagNoDefer = 2, kFSEventStreamCreateFlagWatchRoot = 4, kFSEventStreamCreateFlagFileEvents = 16 };
#define kFSEventStreamEventIdSinceNow 0xFFFFFFFFFFFFFFFFULL
FSEventStreamRef FSEventStreamCreate(CFAllocatorRef allocator, FSEventStreamCallback callback, FSEventStreamContext *context, CFArrayRef paths, FSEventStreamEventId since, CFTimeInterval latency, FSEventStreamCreateFlags flags);
void FSEventStreamSetDispatchQueue(FSEventStreamRef ref, dispatch_queue_t queue);
Boolean FSEventStreamStart(FSEventStreamRef ref);
void FSEventStreamStop(FSEventStreamRef ref);
void FSEventStreamInvalidate(FSEventStreamRef ref);
void FSEventStreamRelease(FSEventStreamRef ref);
