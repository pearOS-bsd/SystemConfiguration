/* The part of the private DiskManagement framework that preboot.m (the copy of the network preferences to the APFS preboot volume) uses. */
#pragma once
#import <Foundation/Foundation.h>
#include <DiskArbitration/DiskArbitration.h>
typedef int DMDiskErrorType;
@protocol DMAsyncDelegate @end
@interface DMManager : NSObject
- (void)setDelegate:(id)delegate;
- (void)setDefaultDASession:(DASessionRef)session;
- (DADiskRef)copyRootDisk:(DMDiskErrorType *)error;
- (void)done;
@end
