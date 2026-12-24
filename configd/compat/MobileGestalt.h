/* libMobileGestalt (header not open): the one question dhcp.c asks */
#pragma once
#include <CoreFoundation/CoreFoundation.h>
#define kMGQProductType CFSTR("ProductType")
CFTypeRef MGCopyAnswer(CFStringRef question, CFDictionaryRef options) __attribute__((weak_import));
