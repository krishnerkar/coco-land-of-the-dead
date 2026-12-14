#include "room.hpp"
#import "Lens.h"
using namespace Mirador;
using std::make_shared;
using std::shared_ptr;
@implementation MIRLens{
    NSString* _root;
    std::unique_ptr<Reel> _reel;
    Operator _nav;
    shared_ptr<Stage> _stage;
    dispatch_queue_t _queue;
    BOOL _building,_inFlight,_saving;
    NSUInteger _rev,_lastRev;
    int _lastPass,_lastWidth;
    BOOL _low,_lastLow;
    double _latency,_change,_correction;
    CGFloat _viewWidth;
    NSInteger _displayCount;
    NSArray<NSString*> *_names,*_titles;
    NSArray<NSNumber*> *_cards;
}
@synthesize names=_names,titles=_titles,cards=_cards;
-(instancetype)initWithRoot:(NSString*)root {
    if((self=[super init])){
        _root=root;_queue=dispatch_queue_create("studio.elhilo.mirador",dispatch_queue_attr_make_with_qos_class(DISPATCH_QUEUE_SERIAL,QOS_CLASS_USER_INITIATED,0));
        _reel=std::make_unique<Reel>(root);
        _stage=make_shared<Stage>();
        NSMutableArray *a=[NSMutableArray array],*b=[NSMutableArray array],*c=[NSMutableArray array];
        for(auto &s:_reel->names)[a addObject:[NSString stringWithUTF8String:s.c_str()]];
        for(auto &s:_reel->titles)[b addObject:[NSString stringWithUTF8String:s.c_str()]];
        for(auto i:_reel->cards)[c addObject:@(i)];
        _names=a.copy;_titles=b.copy;_cards=c.copy;
        _latency=.019;_correction=1;
        [self mark:532];
    }
    return self;
}
-(void)build{
    if(_building||_stage->ready)return;
    _building=YES;auto stage=_stage;NSString* root=_root;
    int rt=NSProcessInfo.processInfo.physicalMemory>=24000000000ll?1:0;
    dispatch_async(_queue,^{@autoreleasepool{
        stage->create(root,rt);
        dispatch_async(dispatch_get_main_queue(),^{
            self->_building=NO;if(self.loaded)self.loaded();
        });
    }});
}
-(int)frame{return _nav.state.number;}
-(int)sceneNumber{return _nav.state.cut;}
-(int)index{return _reel->closest(self.frame);}
-(BOOL)modified{return _nav.altered;}
-(BOOL)loading{return !_stage->ready;}
-(BOOL)saving{return _saving;}
-(NSInteger)displayCount{return _displayCount;}
-(CGFloat)millimeters{return 18./tan(rad(_nav.state.camera.fov)*.5);}
-(double)clock{return _nav.state.time;}
-(int)next:(int)d from:(int)f{return _reel->step(f,d);}
-(int)cutAt:(int)f{return _reel->at(f).cut;}
-(void)refresh{_rev++;_change=CACurrentMediaTime();}
-(void)mark:(int)frame{_nav.set(_reel->at(frame));[self refresh];}
-(void)update:(double)dt reduced:(BOOL)reduced{
    if(_nav.tick(std::clamp(float(dt),.0001f,.051f),reduced))[self refresh];
}
-(void)clear{_nav.rest();}
-(void)setKey:(int)key on:(BOOL)flag{
    if(flag)_nav.keys.insert(key);else _nav.keys.erase(key);
}
-(void)flags:(NSEventModifierFlags)flags{
    _nav.boost=flags&NSEventModifierFlagShift;_nav.precision=flags&NSEventModifierFlagOption;
}
-(void)drag:(NSPoint)d width:(CGFloat)w mode:(int)mode{
    _nav.drag(d.x,d.y,max(1.f,float(w)),mode);[self refresh];
}
-(void)roll:(CGFloat)d{_nav.dolly(d);[self refresh];}
-(void)zoom:(CGFloat)d{_nav.zoom(d);[self refresh];}
-(void)renderAtWidth:(CGFloat)pixels{
    if(_inFlight||_saving||!_stage->ready||pixels<=0)return;
    bool low=CACurrentMediaTime()-_change<.165;
    int w=low?even(1040*_correction):even(std::clamp(double(pixels),1312.,2632.));
    if(low&&_lastRev==_rev)return;
    int j=(_lastRev==_rev&&w==_lastWidth&&_lastLow==low)?_lastPass:0;
    if(!low&&j>=24)return;
    // Lens accumulation runs only on a resting playhead. One moving sample is
    // always interruptible, and each completed exposure has a revision number.
    int to=low?1:j==0?2:j==2?5:min(24,j+4);
    Moment m=_nav.state;
    auto stage=_stage;NSUInteger rev=_rev;
    _inFlight=YES;
    dispatch_async(_queue,^{@autoreleasepool{
        double before=CACurrentMediaTime();
        auto p=stage->proof(m,w,j,to,low?.435f:1.475f,low?.685f:1.f);
        double latency=CACurrentMediaTime()-before;
        dispatch_async(dispatch_get_main_queue(),^{
            self->_inFlight=NO;
            self->_lastRev=rev;self->_lastPass=to;self->_lastLow=low;self->_lastWidth=w;
            if(low){
                self->_latency=.746*self->_latency+.254*latency;
                if(self->_latency>.039)self->_correction=max(.60,self->_correction-.039);
                else if(self->_latency<.024)self->_correction=min(1.,self->_correction+.018);
            }
            if(m.number==self.frame&&(rev==self->_rev||(low&&self.modified))){
                self->_displayCount++;
                if(self.imageReady)self.imageReady(p.lit,p.gray,m.number,low?0:to);
            }
        });
    }});
}
static NSArray* xyz(V a){return @[@(a.x),@(a.y),@(a.z)];}
-(NSData*)viewData{
    auto m=_nav.state;Camera c=m.camera;View v(c,3840,1608,m.time);
    NSDictionary* data=@{@"format":@"El hilo de oro · Mirador 1",@"frame":@(m.number),
       @"eye":xyz(c.eye),@"right":xyz(v.right.v),@"up":xyz(v.up.v),@"back":xyz(-v.forward.v),
       @"lens":@(18/v.right.w),@"focus":@(c.focus),@"aperture":@(c.aperture),
       @"Exposure":@(c.exp),@"Mist":@(c.haze),@"Glow":@(c.bloom),@"Fade":@(c.fade),
       @"worldSeconds":@(m.time),@"cut":@(m.cut),@"edited":@(self.modified)};
    return [NSJSONSerialization dataWithJSONObject:data options:NSJSONWritingPrettyPrinted|NSJSONWritingSortedKeys error:nil];
}
-(void)printTo:(NSURL*)url split:(CGFloat)split completion:(void(^)(BOOL))done{
    if(_saving||!_stage->ready){done(NO);return;}
    _saving=YES;
    auto m=_nav.state;auto stage=_stage;
    dispatch_async(_queue,^{@autoreleasepool{
        auto& g=*stage->lens;
        g.set(5120,2.72f,1.0f);
        g.expose(stage->city->world,m,48,split>=1,48);
        NSFileManager* manager=NSFileManager.defaultManager;
        NSURL* tmp=[url.URLByDeletingLastPathComponent URLByAppendingPathComponent:[@"." stringByAppendingFormat:@"%@.png",NSUUID.UUID.UUIDString]];
        bool ok=g.exportPNG(tmp,split);
        if(ok){
            if([manager fileExistsAtPath:url.path])
                ok=[manager replaceItemAtURL:url withItemAtURL:tmp backupItemName:nil options:0 resultingItemURL:nil error:nil];
            else ok=[manager moveItemAtURL:tmp toURL:url error:nil];
        }
        if([manager fileExistsAtPath:tmp.path])[manager removeItemAtURL:tmp error:nil];
        g.set(912,.44f,.66f);
        dispatch_async(dispatch_get_main_queue(),^{
            self->_saving=NO;self->_lastRev=0;done(ok);
        });
    }});
}
@end
