/* The parts of Security.framework that configd and the SystemConfiguration headers name (the framework itself answers at run time). */
#pragma once
#include <CoreFoundation/CoreFoundation.h>
#include <Security/Authorization.h>
#include <Security/SecTask.h>
uint32_t SecTaskGetCodeSignStatus(SecTaskRef task);
typedef struct __SecKeychain *SecKeychainRef;
typedef struct __SecKeychainItem *SecKeychainItemRef;
typedef struct __SecIdentity *SecIdentityRef;
typedef struct __SecCertificate *SecCertificateRef;
typedef struct __SecAccess *SecAccessRef;
