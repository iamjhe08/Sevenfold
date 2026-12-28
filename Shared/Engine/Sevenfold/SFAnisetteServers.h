//
//  SFAnisetteServers.h
//  Sevenfold
//
//  The list of anisette servers, the order they are tried in, and their last
//  known status. Sign-in moves to the next server when one stalls or errors.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Client identity sent to Apple (the current Mac profile).
extern NSString *const SFClientIdentity;
/// User agent for akd-style Apple requests.
extern NSString *const SFAkdUserAgent;
/// The identity used before Dec 2026. Kept only for anisette identities that were provisioned with it.
extern NSString *const SFLegacyClientIdentity;
extern NSString *const SFLegacyAkdUserAgent;
/// Since 2026-12-25 Apple's GrandSlam wants every request to name the app that is calling it.
extern NSString *const SFClientAppName;
extern NSString *const SFClientBundleID;
/// Serial number sent when the anisette data has none (Apple refuses 0).
extern NSString *const SFFallbackSerial;

@interface SFAnisetteServers : NSObject

/// Each server: @{ @"name": NSString, @"url": NSString (https://host) }
+ (NSArray<NSDictionary *> *)servers;
+ (void)setServers:(NSArray<NSDictionary *> *)servers;
+ (NSArray<NSDictionary *> *)defaultServers;

/// Adds (or moves) a server to the top of the list and makes it the one tried first.
+ (BOOL)automaticFallback;
+ (void)setAutomaticFallback:(BOOL)enabled;

/// Server URLs in the order to try for the next request.
+ (NSArray<NSString *> *)orderedServerURLs;

/// Records how a server behaved. Successful servers are tried first next time.
+ (void)recordResultForServer:(NSString *)url success:(BOOL)success milliseconds:(NSInteger)ms;

/// @{ url: @{ @"ok": NSNumber, @"ms": NSNumber, @"date": NSDate } }
+ (NSDictionary<NSString *, NSDictionary *> *)statuses;
+ (nullable NSString *)lastGoodServer;
+ (NSString *)nameForServer:(NSString *)url;

/// Checks /v3/client_info on every server and records the result.
+ (void)testAllServersWithCompletion:(void (^)(void))completion;

@end

NS_ASSUME_NONNULL_END
