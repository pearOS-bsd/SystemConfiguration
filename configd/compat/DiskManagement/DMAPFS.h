#pragma once
#import <DiskManagement/DMManager.h>
@interface DMAPFS : NSObject
- (instancetype)initWithManager:(DMManager *)manager;
- (DMDiskErrorType)updatePrebootForVolume:(DADiskRef)disk options:(NSDictionary *)options;
@end
