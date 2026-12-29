/* CoreFoundation's bridge between property lists and XPC objects (private header; CoreFoundation exports both). */
#pragma once
#include <CoreFoundation/CoreFoundation.h>
#include <xpc/xpc.h>
xpc_object_t _CFXPCCreateXPCObjectFromCFObject(CFTypeRef object);
CFTypeRef _CFXPCCreateCFObjectFromXPCObject(xpc_object_t object);
