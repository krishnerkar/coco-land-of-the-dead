#import <Cocoa/Cocoa.h>

NS_ASSUME_NONNULL_BEGIN
@interface MIRLens:NSObject
@property (readonly) NSArray<NSString*> *names, *titles;
@property (readonly) NSArray<NSNumber*> *cards;
@property (readonly) int frame, sceneNumber, index;
@property (readonly) BOOL modified, loading, saving;
@property (readonly) CGFloat millimeters;
@property (readonly) double clock;
@property (readonly) NSInteger displayCount;
@property (copy,nullable) void(^imageReady)(NSImage *picture, NSImage *geometry, int frame, int passes);
@property (copy,nullable) void(^loaded)(void);
-(instancetype)initWithRoot:(NSString*)root;
-(void)build;
-(void)mark:(int)frame;
-(int)next:(int)direction from:(int)frame;
-(int)cutAt:(int)frame;
-(void)renderAtWidth:(CGFloat)pixels;
-(void)update:(double)dt reduced:(BOOL)reduced;
-(void)clear;
-(void)setKey:(int)key on:(BOOL)flag;
-(void)flags:(NSEventModifierFlags)flags;
-(void)drag:(NSPoint)offset width:(CGFloat)width mode:(int)mode;
-(void)roll:(CGFloat)delta;
-(void)zoom:(CGFloat)delta;
-(NSData*)viewData;
-(void)printTo:(NSURL*)url split:(CGFloat)split completion:(void(^)(BOOL success))done;
@end
NS_ASSUME_NONNULL_END
