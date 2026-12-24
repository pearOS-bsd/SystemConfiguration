/* The part of the private CoreWiFi framework that Plugins/common/WiFiUtil.m uses.  [CWFInterface class] is nil where the framework is absent. */
#pragma once
#import <Foundation/Foundation.h>
@interface CWFScanResult : NSObject
- (BOOL)isPersonalHotspot;
- (NSString *)networkName;
- (BOOL)isMetered;
- (NSData *)SSID;
@end
@interface CWFInterface : NSObject
- (instancetype)init;
- (void)activate;
- (void)invalidate;
- (BOOL)setInterfaceName:(NSString *)name;
- (CWFScanResult *)currentScanResult;
- (CWFScanResult *)currentKnownNetworkProfile;
@end
