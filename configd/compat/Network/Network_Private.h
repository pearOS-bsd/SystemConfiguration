/* The network agent classes of Network.framework that IPMonitor registers its DNS and proxy agents with (private header not open; the framework answers at run time). */
#pragma once
#import <Foundation/Foundation.h>
#ifndef NS_VALID_UNTIL_END_OF_SCOPE
#define NS_VALID_UNTIL_END_OF_SCOPE __attribute__((objc_precise_lifetime))
#endif
#include <nw/private.h>
#import <Foundation/NSUUID.h>
@protocol NWNetworkAgent <NSObject>
@property (strong) NSUUID *agentUUID;
@property (copy) NSString *agentDescription;
@property (getter=isActive) BOOL active;
@property (getter=isKernelActivated) BOOL kernelActivated;
@property (getter=isUserActivated) BOOL userActivated;
@property (getter=isVoluntary) BOOL voluntary;
@property (getter=isSpecificUseOnly) BOOL specificUseOnly;
+ (NSString *)agentDomain;
+ (NSString *)agentType;
- (NSData *)copyAgentData;
@optional
- (BOOL)startAgentWithOptions:(NSDictionary *)options;
+ (id<NWNetworkAgent>)agentFromData:(NSData *)data;
@end
@interface NWNetworkAgentRegistration : NSObject
- (instancetype)initWithNetworkAgentClass:(Class)cls;
- (BOOL)registerNetworkAgent:(id<NWNetworkAgent>)agent;
- (BOOL)updateNetworkAgent:(id<NWNetworkAgent>)agent;
- (BOOL)unregisterNetworkAgent;
@end
