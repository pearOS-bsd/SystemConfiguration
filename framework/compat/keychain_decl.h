/* The file keychain calls of SCPreferencesKeychainPrivate.c (Security.framework; the SDK headers of the open tree do not carry them).  Types and four character
 * codes as SecKeychain.h / SecKeychainItem.h of apple-oss-distributions/Security. */
#pragma once
#include <CoreFoundation/CoreFoundation.h>
#include <Security/Security.h>
typedef uint32_t SecKeychainAttrType;
typedef uint32_t SecItemClass;
typedef struct { SecKeychainAttrType tag; uint32_t length; void *data; } SecKeychainAttribute;
typedef struct { uint32_t count; SecKeychainAttribute *attr; } SecKeychainAttributeList;
enum { kSecGenericPasswordItemClass = 'genp' };
enum { kSecDescriptionItemAttr = 'desc', kSecLabelItemAttr = 'labl', kSecAccountItemAttr = 'acct', kSecServiceItemAttr = 'svce' };
enum { kSecPreferencesDomainSystem = 1 };
enum { kSecUseOnlyUID = 1 };	/* SecAccess.h, SecAccessOwnerType */
#ifndef errSecItemNotFound
enum { errSecItemNotFound = -25300 };
#endif
extern const CFStringRef kSecClass, kSecClassGenericPassword, kSecAttrService, kSecMatchSearchList, kSecReturnRef, kSecMatchLimit, kSecMatchLimitAll, kSecMatchLimitOne, kSecReturnAttributes, kSecReturnData, kSecReturnPersistentRef, kSecAttrAccount, kSecAttrAccessGroup, kSecAttrLabel, kSecAttrDescription;
OSStatus SecItemCopyMatching(CFDictionaryRef query, CFTypeRef *result);
OSStatus SecKeychainCopyDomainDefault(int domain, SecKeychainRef *keychain);
OSStatus SecKeychainItemCopyContent(SecKeychainItemRef item, SecItemClass *itemClass, SecKeychainAttributeList *attrList, uint32_t *length, void **outData);
OSStatus SecKeychainItemFreeContent(SecKeychainAttributeList *attrList, void *data);
OSStatus SecKeychainItemModifyContent(SecKeychainItemRef item, const SecKeychainAttributeList *attrList, uint32_t length, const void *data);
OSStatus SecKeychainItemCreateFromContent(SecItemClass itemClass, SecKeychainAttributeList *attrList, uint32_t length, const void *data, SecKeychainRef keychain, SecAccessRef initialAccess, SecKeychainItemRef *itemRef);
OSStatus SecKeychainItemDelete(SecKeychainItemRef item);
OSStatus SecAccessCreateWithOwnerAndACL(uid_t userId, gid_t groupId, uint32_t ownerType, CFArrayRef acls, CFErrorRef *error);
