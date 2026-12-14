#import <Cocoa/Cocoa.h>
#import <QuartzCore/QuartzCore.h>
#import <AVFoundation/AVFoundation.h>
#import <UniformTypeIdentifiers/UniformTypeIdentifiers.h>
#import "Lens.h"

static NSColor *paint(unsigned ink) {
    return [NSColor colorWithSRGBRed:((ink>>16)&255)/255.0 green:((ink>>8)&255)/255.0 blue:(ink&255)/255.0 alpha:1];
}
static NSColor* gold(){return paint(0xF9C17D);}
static NSColor* paper(){return paint(0xFFF7E9);}
static NSColor* ash(){return paint(0xB9B2B4);}
static NSColor* night(){return paint(0x121116);}
static NSFont* roman(CGFloat n){return [NSFont fontWithName:@"Baskerville" size:n]?:[NSFont systemFontOfSize:n];}
static NSFont* plain(CGFloat n){return [NSFont systemFontOfSize:n weight:NSFontWeightMedium];}
static NSFont* clockFace(CGFloat n){return [NSFont monospacedDigitSystemFontOfSize:n weight:NSFontWeightMedium];}
static NSImage* symbol(NSString* name,NSString* description,CGFloat points){
    NSImage* a=[NSImage imageWithSystemSymbolName:name accessibilityDescription:description];
    return [a imageWithSymbolConfiguration:[NSImageSymbolConfiguration configurationWithPointSize:points weight:NSFontWeightMedium]];
}
static NSString* timecode(int f){
    int frames=MAX(f-1,0);
    return [NSString stringWithFormat:@"%02d:%02d:%02d",frames/1440,(frames/24)%60,frames%24];
}
static NSRect fitScreen(NSRect area){
    CGFloat w=MIN(area.size.width,area.size.height*160/67);
    return NSMakeRect(round(NSMidX(area)-w*.5),round(NSMidY(area)-w*67/320),round(w),round(w*67/160));
}
static void fillCurve(NSRect area,CGFloat r,NSColor* color){
    [color setFill];[[NSBezierPath bezierPathWithRoundedRect:area xRadius:r yRadius:r]fill];
}
static void textCenter(NSString* text,NSFont* font,NSColor* color,NSRect area){
    NSDictionary *style=@{NSFontAttributeName:font,NSForegroundColorAttributeName:color};
    NSSize size=[text sizeWithAttributes:style];
    [text drawAtPoint:NSMakePoint(round(NSMidX(area)-size.width*.5),round(NSMidY(area)-size.height*.5)) withAttributes:style];
}
static NSTextField* label(NSView* view,NSString* s,NSFont* face,NSColor* c,NSTextAlignment alignment=NSTextAlignmentLeft){
    NSTextField* f=[NSTextField labelWithString:s];f.font=face;f.textColor=c;f.alignment=alignment;
    f.lineBreakMode=NSLineBreakByTruncatingTail;f.maximumNumberOfLines=1;
    f.selectable=NO;f.editable=NO;[view addSubview:f];return f;
}
static void place(NSView* v,NSRect frame){
    if(!NSEqualRects(frame,v.frame))v.frame=frame;
}
static NSRect rect(double x,double y,double width,double height){
    return NSMakeRect(round(x),round(y),MAX(1,round(width)),MAX(1,round(height)));
}
static BOOL highContrast(){return NSWorkspace.sharedWorkspace.accessibilityDisplayShouldIncreaseContrast;}
static BOOL stillUI(){return NSWorkspace.sharedWorkspace.accessibilityDisplayShouldReduceMotion;}

@interface HoverButton:NSButton
@property(nonatomic) BOOL over;
@property(nonatomic) BOOL picked;
@property BOOL tab;
@property BOOL jewel;
@property(strong) NSImage* slide;
@property CGFloat imageWidth;
@end
@implementation HoverButton{
    NSTrackingArea* _track;
}
-(BOOL)isFlipped{return YES;}
-(BOOL)acceptsFirstResponder{return YES;}
-(void)setPicked:(BOOL)p{_picked=p;self.needsDisplay=YES;}
-(void)setOver:(BOOL)v{_over=v;self.needsDisplay=YES;}
-(void)updateTrackingAreas{
    if(_track)[self removeTrackingArea:_track];
    _track=[[NSTrackingArea alloc]initWithRect:NSZeroRect options:NSTrackingActiveInKeyWindow|NSTrackingMouseEnteredAndExited|NSTrackingInVisibleRect owner:self userInfo:nil];
    [self addTrackingArea:_track];[super updateTrackingAreas];
}
-(void)resetCursorRects{[self addCursorRect:self.bounds cursor:NSCursor.pointingHandCursor];}
-(void)mouseEntered:(NSEvent*)e{self.over=YES;}
-(void)mouseExited:(NSEvent*)e{self.over=NO;}
-(void)drawRect:(NSRect)r{
    NSRect q=self.bounds;BOOL down=self.highlighted;
    if(self.slide){
        NSRect gate=NSInsetRect(q,3.5,3.5);
        [NSGraphicsContext saveGraphicsState];
        [[NSBezierPath bezierPathWithRoundedRect:gate xRadius:4 yRadius:4]addClip];
        CGFloat ratio=self.slide.size.width/self.slide.size.height;
        CGFloat w=MAX(NSWidth(gate),NSHeight(gate)*ratio);
        [self.slide drawInRect:NSMakeRect(NSMidX(gate)-w/2,NSMidY(gate)-w/(ratio*2),w,w/ratio)
                 fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:down?.66:(_over||_picked)?1:.78 respectFlipped:YES hints:nil];
        [NSGraphicsContext restoreGraphicsState];
        if(_picked||_over||self.window.firstResponder==self){
            NSBezierPath* border=[NSBezierPath bezierPathWithRoundedRect:NSInsetRect(q,1,1) xRadius:6.5 yRadius:6.5];
            border.lineWidth=_picked?2:1.25;[(_picked?gold():paper())setStroke];[border stroke];
        }
        return;
    }
    if(_tab){
        if(_picked||down||_over)fillCurve(NSInsetRect(q,1,1),14,_picked?paint(0x524235):paint(down?0x3F3B40:0x2F2C31));
        textCenter(self.title,plain(12.8),_picked?gold():_over?paper():highContrast()?paper():ash(),q);
        return;
    }
    if(_jewel||_over||down){
        NSRect sphere=NSInsetRect(q,1,1);
        fillCurve(sphere,NSHeight(sphere)/2,_jewel?(down?paint(0xD59853):_over?paint(0xFFCF93):gold()):paint(down?0x413D45:0x29272E));
    }
    if(self.image){
        double w=_imageWidth>0?_imageWidth:17;
        double a=self.image.size.width/self.image.size.height;
        double h=w/MAX(a,.94);w=h*a;
        NSRect icon=rect((NSWidth(q)-w)/2+(_jewel&&[self.title isEqualToString:@"Play"]?1:0),(NSHeight(q)-h)/2,w,h);
        NSImage *shape=[self.image copy];
        [shape lockFocus];
        [(_jewel?night():_over?gold():paper())set];
        NSRectFillUsingOperation(NSMakeRect(0,0,shape.size.width,shape.size.height),NSCompositingOperationSourceIn);
        [shape unlockFocus];
        [shape drawInRect:icon fromRect:NSZeroRect operation:NSCompositingOperationSourceOver fraction:self.enabled?1:.45 respectFlipped:YES hints:nil];
    }
}
@end

static HoverButton* action(NSView* view,id host,SEL perform,NSString* name,NSString* title,NSString* tooltip,NSInteger tag=0,CGFloat size=17){
    HoverButton *b=[[HoverButton alloc]initWithFrame:NSZeroRect];
    b.target=host;b.action=perform;b.title=title;b.bordered=NO;b.focusRingType=NSFocusRingTypeNone;b.tag=tag;
    b.toolTip=tooltip;b.accessibilityLabel=title;b.accessibilityHelp=tooltip;
    if(name.length)b.image=symbol(name,title,size);
    b.imageWidth=size;[view addSubview:b];return b;
}

@interface TopBar:NSView
@end
@implementation TopBar
-(BOOL)isFlipped{return YES;}
-(BOOL)mouseDownCanMoveWindow{return YES;}
-(void)mouseDown:(NSEvent*)event{
    if(event.clickCount==2)[self.window zoom:nil];else [self.window performWindowDragWithEvent:event];
}
@end

@interface Playhead:NSControl
@property(nonatomic) int mark;
@property (copy) NSArray<NSNumber*> *stops;
@property (copy) void(^request)(int frame,BOOL done);
@end
@implementation Playhead
-(void)setMark:(int)mark{if(mark!=_mark){_mark=mark;self.needsDisplay=YES;}}
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)isAccessibilityElement{return YES;}
-(NSString*)accessibilityRole{return NSAccessibilitySliderRole;}
-(id)accessibilityValue{return @(_mark);}
-(id)accessibilityMinValue{return @1;}
-(id)accessibilityMaxValue{return @2160;}
-(NSString*)accessibilityLabel{return @"Film frame";}
-(NSString*)accessibilityValueDescription{return timecode(_mark);}
-(BOOL)accessibilityPerformIncrement{self.request(MIN(2160,_mark+1),YES);return YES;}
-(BOOL)accessibilityPerformDecrement{self.request(MAX(1,_mark-1),YES);return YES;}
-(void)resetCursorRects{[self addCursorRect:self.bounds cursor:NSCursor.pointingHandCursor];}
-(void)point:(NSEvent*)e final:(BOOL)done{
    double x=[self convertPoint:e.locationInWindow fromView:nil].x;
    int f=1+int(round((x-6)/(NSWidth(self.bounds)-12)*2159));
    f=MIN(MAX(1,f),2160);
    if(e.modifierFlags&NSEventModifierFlagShift){
        int min=2160,best=1;
        for(NSNumber* s in _stops)if(abs(s.intValue-f)<min){best=s.intValue;min=abs(best-f);}
        f=best;
    }
    if(self.request)self.request(f,done);
}
-(void)mouseDown:(NSEvent*)e{[self point:e final:NO];}
-(void)mouseDragged:(NSEvent*)e{[self point:e final:NO];}
-(void)mouseUp:(NSEvent*)e{[self point:e final:YES];}
-(void)keyDown:(NSEvent*)e{
    if(e.keyCode==124)[self accessibilityPerformIncrement];
    else if(e.keyCode==123)[self accessibilityPerformDecrement];else [super keyDown:e];
}
-(void)drawRect:(NSRect)dirty{
    CGFloat y=round(NSMidY(self.bounds)),length=NSWidth(self.bounds)-12;
    CGFloat width=length*MAX(0,_mark-1)/2159.;
    fillCurve(NSMakeRect(6,y-1.5,length,3),1.5,paint(highContrast()?0x969096:0x433F48));
    fillCurve(NSMakeRect(6,y-1.5,width,3),1.5,gold());
    for(NSNumber* n in _stops){
        CGFloat x=6+length*(n.intValue-1)/2159.;
        if(fabs(x-width-6)<5)continue;
        fillCurve(NSMakeRect(x-1.15,y-3,2.3,6),1.15,n.intValue<=_mark?paper():paint(0x817981));
    }
    fillCurve(NSMakeRect(width+.5,y-5.5,11,11),5.5,paper());
}
@end

@class StageView;
@protocol ShotInput
-(void)mouseActivity;
-(void)toggle:(id)sender;
-(BOOL)press:(NSEvent*)e down:(BOOL)down;
-(void)flagsChanged:(NSEvent*)e;
-(void)track:(NSPoint)d width:(CGFloat)w mode:(int)m;
-(void)roll:(CGFloat)delta;
-(void)zoom:(CGFloat)delta;
-(void)fullscreen:(id)sender;
-(void)resetView:(id)sender;
@end
@interface StageView:NSView
@property(weak)id<ShotInput> input;
@property(nonatomic) int mode;
@property(nonatomic) CGFloat split;
@property(nonatomic) BOOL inFilm;
@property (strong) NSImage* light;
@property (strong) NSImage* clay;
@property (strong) AVPlayerLayer *screen;
-(void)showImages:(NSImage*)lit clay:(NSImage*)gray;
@end
@implementation StageView{
    NSPoint _last,_start;
    BOOL _gripped,_drag;
    int _dragMode;
}
-(BOOL)isFlipped{return YES;}
-(BOOL)acceptsFirstResponder{return YES;}
-(BOOL)acceptsFirstMouse:(NSEvent*)e{return YES;}
-(void)setMode:(int)m{_mode=m;self.needsDisplay=YES;[self.window invalidateCursorRectsForView:self];}
-(void)setSplit:(CGFloat)x{_split=fmin(.999,fmax(.001,x));self.needsDisplay=YES;[self.window invalidateCursorRectsForView:self];}
-(void)setInFilm:(BOOL)flag{
    _inFilm=flag;
    [CATransaction begin];[CATransaction setDisableActions:YES];_screen.hidden=!flag;[CATransaction commit];
    [self.window invalidateCursorRectsForView:self];
}
-(void)showImages:(NSImage*)lit clay:(NSImage*)gray{
    _light=lit;_clay=gray;[self setNeedsDisplay:YES];
}
-(void)layout{
    [super layout];[CATransaction begin];[CATransaction setDisableActions:YES];
    _screen.frame=self.bounds;[CATransaction commit];
}
-(void)resetCursorRects{
    [self addCursorRect:self.bounds cursor:_inFilm?NSCursor.pointingHandCursor:NSCursor.openHandCursor];
    if(!_inFilm&&_mode==1)[self addCursorRect:NSMakeRect(_split*NSWidth(self.bounds)-14,0,28,NSHeight(self.bounds)) cursor:NSCursor.resizeLeftRightCursor];
}
-(void)drawRect:(NSRect)dirty{
    NSRect b=self.bounds;
    [NSColor.blackColor setFill];NSRectFill(b);
    if(!_light)return;
    [NSGraphicsContext currentContext].imageInterpolation=NSImageInterpolationHigh;
    [_light drawInRect:b fromRect:NSZeroRect operation:NSCompositingOperationCopy fraction:1 respectFlipped:YES hints:nil];
    if(!_clay||_mode==0)return;
    CGFloat x=round(NSWidth(b)*_split);
    [NSGraphicsContext saveGraphicsState];
    if(_mode==1)NSRectClip(NSMakeRect(0,0,x,NSHeight(b)));
    [_clay drawInRect:b fromRect:NSZeroRect operation:NSCompositingOperationCopy fraction:1 respectFlipped:YES hints:nil];
    [NSGraphicsContext restoreGraphicsState];
    if(_mode==1){
        [paper()setFill];NSRectFill(NSMakeRect(x-.75,0,1.5,NSHeight(b)));
        CGFloat y=NSMidY(b);
        [[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(x-15,y-15,30,30)]fill];
        [[night() colorWithAlphaComponent:.89]setStroke];
        for(int side:{-1,1}){
            NSBezierPath* chevron=[NSBezierPath bezierPath];chevron.lineCapStyle=NSLineCapStyleRound;chevron.lineJoinStyle=NSLineJoinStyleRound;
            [chevron moveToPoint:NSMakePoint(x+4*side,y-4.5)];
            [chevron lineToPoint:NSMakePoint(x+8*side,y)];
            [chevron lineToPoint:NSMakePoint(x+4*side,y+4.5)];
            chevron.lineWidth=1.8;[chevron stroke];
        }
    }
}
-(void)mouseDown:(NSEvent*)e{
    [self.window makeFirstResponder:self];[_input mouseActivity];
    _start=_last=[self convertPoint:e.locationInWindow fromView:nil];_drag=NO;
    _gripped=_mode==1&&!_inFilm&&fabs(_start.x-_split*NSWidth(self.bounds))<=16;
    _dragMode=e.type==NSEventTypeRightMouseDown||(e.modifierFlags&NSEventModifierFlagOption)?1:(e.modifierFlags&NSEventModifierFlagShift)?2:0;
    if(!_gripped)[NSCursor.closedHandCursor set];
}
-(void)rightMouseDown:(NSEvent*)e{[self mouseDown:e];}
-(void)mouseDragged:(NSEvent*)e{
    NSPoint p=[self convertPoint:e.locationInWindow fromView:nil];
    if(!_drag&&hypot(p.x-_start.x,p.y-_start.y)<1.7)return;
    _drag=YES;[_input mouseActivity];
    if(_gripped)self.split=(_split*NSWidth(self.bounds)+p.x-_last.x)/NSWidth(self.bounds);
    else [_input track:NSMakePoint(p.x-_last.x,p.y-_last.y) width:NSWidth(self.bounds) mode:_dragMode];
    _last=p;
}
-(void)rightMouseDragged:(NSEvent*)e{[self mouseDragged:e];}
-(void)mouseUp:(NSEvent*)e{
    if(!_drag&&!_gripped){
        if(_inFilm)[_input toggle:self];
        else if(e.clickCount>1)[_input resetView:self];
    }
    _drag=NO;_gripped=NO;[self.window invalidateCursorRectsForView:self];
}
-(void)rightMouseUp:(NSEvent*)e{[self mouseUp:e];}
-(void)scrollWheel:(NSEvent*)e{
    CGFloat dy=e.scrollingDeltaY*(e.hasPreciseScrollingDeltas?.0024:.034);
    if(e.modifierFlags&NSEventModifierFlagCommand)[_input zoom:dy*2.4];else [_input roll:dy];
}
-(void)magnifyWithEvent:(NSEvent*)e{[_input zoom:e.magnification];}
-(void)keyDown:(NSEvent*)e{if(![_input press:e down:YES])[super keyDown:e];}
-(void)keyUp:(NSEvent*)e{if(![_input press:e down:NO])[super keyUp:e];}
-(void)flagsChanged:(NSEvent*)e{[_input flagsChanged:e];}
@end
