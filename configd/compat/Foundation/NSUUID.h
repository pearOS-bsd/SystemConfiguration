/* NSUUID is missing from the open Foundation headers. */
#pragma once
#import <Foundation/NSObject.h>
#import <Foundation/NSString.h>
@interface NSUUID : NSObject <NSCopying>
+ (instancetype)UUID;
- (instancetype)initWithUUIDBytes:(const unsigned char *)bytes;
- (NSString *)UUIDString;
- (void)getUUIDBytes:(unsigned char *)bytes;
@end
