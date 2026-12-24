/* The NECP policy classes of NetworkExtension.framework that IPMonitor and QoSMarking use (private header not open; the framework answers at run time). */
#pragma once
#import <Foundation/Foundation.h>
#import <Foundation/NSUUID.h>
typedef NS_ENUM(NSInteger, NEPolicyConditionType) { NEPolicyConditionTypeNone = 0, NEPolicyConditionTypeDomain = 1, NEPolicyConditionTypeScopedInterface = 2, NEPolicyConditionTypeAllInterfaces = 3 };
typedef NS_ENUM(NSInteger, NEPolicySessionPriority) { NEPolicySessionPriorityDefault = 0, NEPolicySessionPriorityControl = 1, NEPolicySessionPriorityPrivilegedTunnel = 2, NEPolicySessionPriorityHigh = 3 };
typedef NS_ENUM(NSInteger, NEPolicyRouteRuleAction) { NEPolicyRouteRuleActionNone = 0, NEPolicyRouteRuleActionDeny = 1, NEPolicyRouteRuleActionQoSMarking = 2 };
@interface NEPolicyCondition : NSObject
+ (NEPolicyCondition *)domain:(NSString *)domain;
+ (NEPolicyCondition *)allInterfaces;
+ (NEPolicyCondition *)scopedInterface:(NSString *)interfaceName;
+ (NEPolicyCondition *)effectiveApplication:(NSUUID *)uuid;
@end
@interface NEPolicyRouteRule : NSObject
+ (NEPolicyRouteRule *)routeRuleWithAction:(NEPolicyRouteRuleAction)action forInterfaceName:(NSString *)interfaceName;
@end
@interface NEPolicyResult : NSObject
+ (NEPolicyResult *)drop;
+ (NEPolicyResult *)netAgentUUID:(NSUUID *)uuid;
+ (NEPolicyResult *)skipWithOrder:(uint32_t)order;
+ (NEPolicyResult *)routeRules:(NSArray *)rules;
+ (NEPolicyResult *)removeNetworkAgentDomain:(NSString *)domain agentType:(NSString *)type;
@end
@interface NEPolicy : NSObject
- (instancetype)initWithOrder:(uint32_t)order result:(NEPolicyResult *)result conditions:(NSArray *)conditions;
@end
@interface NEPolicySession : NSObject
- (instancetype)init;
- (NSUInteger)addPolicy:(NEPolicy *)policy;
- (BOOL)removePolicyWithID:(NSUInteger)policyID;
- (NEPolicy *)policyWithID:(NSUInteger)policyID;
- (BOOL)removeAllPolicies;
- (BOOL)apply;
- (void)setPriority:(NEPolicySessionPriority)priority;
@end
@interface NEProcessInfo : NSObject
+ (NSArray *)copyUUIDsForExecutable:(NSString *)path;
+ (NSArray *)copyUUIDsForBundleID:(NSString *)bundleID uid:(uid_t)uid;
@end
