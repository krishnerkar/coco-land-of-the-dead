// Mirador • A screening that can stop at any of the 2,160 camera positions.
#include <algorithm>
#include <cmath>
#include <vector>
#import "Screen.h"
static BOOL qa=NO;
static NSString* reportDir=nil;
static NSString* resourceDir(void){
    NSString* override=qa?NSProcessInfo.processInfo.environment[@"MIR_RESOURCES"]:nil;
    return override.length?override:NSBundle.mainBundle.resourcePath;
}
static NSString* resource(NSString* item){return [resourceDir() stringByAppendingPathComponent:item];}
static NSImage* readImage(NSString* item){return [[NSImage alloc]initWithContentsOfFile:resource(item)];}
static int clampFrame(NSInteger f){return (int)MIN(2160,MAX(1,f));}

@interface MIRScreen:NSView<ShotInput,NSWindowDelegate>
-(instancetype)initWithFrame:(NSRect)rect;
-(void)begin;
-(void)resetView:(id)sender;
-(void)home:(id)sender;
-(void)restart:(id)sender;
-(void)step:(id)sender;
-(void)byFrame:(id)sender;
-(void)save:(id)sender;
-(void)saveCamera:(id)sender;
-(void)selectMode:(id)sender;
-(void)showHelp:(id)sender;
-(void)credits:(id)sender;
-(void)clean:(id)sender;
-(void)runTests;
@end

@implementation MIRScreen{
    MIRLens* _lens;
    StageView* _stage;
    AVPlayer* _player;
    id _ending;
    NSTimer* _pulse;
    NSTrackingArea* _track;
    NSView* _bar;
    TopBar* _top;
    NSView* _tabs;
    NSTextField *_title,*_subtitle,*_cardName,*_number,*_hints,*_time,*_end;
    HoverButton *_play,*_back,*_forward,*_audio,*_start,*_fs,*_help,*_save,*_reset;
    NSMutableArray<HoverButton*> *_modes,*_cards;
    Playhead* _line;
    NSPopover *_guide;
    double _previous,_activity,_until;
    NSString *_notice;
    BOOL _scrubbing,_movie,_waiting,_exhausted,_hide,_autoHide,_mute,_begun;
    NSInteger _revision;
    int _frame,_showing,_progress;
    NSArray<NSImage*> *_covers;
}
-(BOOL)isFlipped{return YES;}
-(BOOL)acceptsFirstResponder{return YES;}
-(NSView*)firstView{return _stage;}
-(instancetype)initWithFrame:(NSRect)bounds{
    if((self=[super initWithFrame:bounds])){
        _lens=[[MIRLens alloc]initWithRoot:resourceDir()];
        _frame=_lens.frame;
        self.wantsLayer=YES;self.layer.backgroundColor=night().CGColor;
        _stage=[StageView new];_stage.wantsLayer=YES;_stage.input=self;_stage.split=.50;
        _stage.layer.backgroundColor=NSColor.blackColor.CGColor;
        _stage.accessibilityLabel=@"Three-dimensional film set";
        _stage.accessibilityHelp=@"Drag to orbit the subject. Press space to play or pause. Use the arrow keys to move between photographs.";
        [self addSubview:_stage];
        [self makeBar];
        [self makeFilm];
        __weak MIRScreen* weak=self;
        _lens.loaded=^{MIRScreen* s=weak;if(s)[s refreshControls];};
        _lens.imageReady=^(NSImage* image,NSImage* gray,int frame,int passes){
            MIRScreen* s=weak;if(!s||s->_movie||s->_scrubbing||s->_frame!=frame)return;
            s->_progress=passes;s->_showing=frame;
            [s->_stage showImages:image clay:gray];
            s->_stage.inFilm=NO;[s refreshControls];
        };
        [self cover:2];
        [self refreshControls];
    }
    return self;
}
-(void)makeBar{
    _top=[TopBar new];[self addSubview:_top];
    _title=label(_top,@"Mirador",plain(14.5),paper());
    _subtitle=label(_top,@"El hilo de oro",roman(16.5),ash());
    _tabs=[NSView new];_tabs.wantsLayer=YES;_tabs.layer.cornerRadius=16;
    _tabs.layer.backgroundColor=paint(0x242229).CGColor;
    [_top addSubview:_tabs];
    _modes=[NSMutableArray array];
    NSArray* modes=@[@"Light",@"Compare",@"Clay"];
    NSArray* hints=@[@"Explore the lit set    L",@"Drag the divider to reveal the geometry    C",@"See the model under a sculpting light    G"];
    for(int i=0;i<3;i++){
        HoverButton* b=action(_tabs,self,@selector(selectMode:),nil,modes[i],hints[i],i);
        b.tab=YES;[_modes addObject:b];
    }
    _modes[0].picked=YES;
    _save=action(_top,self,@selector(saveOptions:),@"square.and.arrow.up",@"Export",@"Save a 5K still or a camera for Blender",0,16);
    _reset=action(_top,self,@selector(resetView:),@"viewfinder",@"Reset view",@"Return to this frame’s original lens and position    R",0,17);
    _help=action(_top,self,@selector(showHelp:),@"questionmark.circle",@"Controls",@"Camera and playback controls    ?",0,18);
    _bar=[NSView new];[self addSubview:_bar];
    // The footer uses AppKit's default bottom-left origin.
    _play=action(_bar,self,@selector(toggle:),@"play.fill",@"Play",@"Play from this frame    Space",0,15);
    _play.jewel=YES;
    _back=action(_bar,self,@selector(step:),@"backward.end.fill",@"Previous view",@"Previous photograph    ←",-1,15);
    _forward=action(_bar,self,@selector(step:),@"forward.end.fill",@"Next view",@"Next photograph    →",1,15);
    _start=action(_bar,self,@selector(restart:),@"arrow.counterclockwise",@"Play from start",@"Play the entire 90-second film    ⇧ Space",0,15);
    _audio=action(_bar,self,@selector(mute:),@"speaker.wave.2.fill",@"Mute",@"Mute soundtrack    M",0,18);
    _fs=action(_bar,self,@selector(fullscreen:),@"arrow.up.left.and.arrow.down.right",@"Full screen",@"Toggle full screen    F",0,15);
    _line=[Playhead new];[_bar addSubview:_line];
    _line.stops=_lens.cards;_line.mark=_frame;_line.toolTip=@"Scrub the film. Hold Shift to snap to a photograph.";
    __weak MIRScreen* weak=self;
    _line.request=^(int current,BOOL done){[weak scrub:current done:done];};
    _time=label(_bar,@"00:22:03",clockFace(12),paper(),NSTextAlignmentCenter);
    _end=label(_bar,@"01:30:00",clockFace(12),ash(),NSTextAlignmentCenter);
    _cardName=label(_bar,@"El Mirador",roman(24),paper());
    _number=label(_bar,@"0532",clockFace(12.2),gold());
    _hints=label(_bar,@"",plain(12.5),ash(),NSTextAlignmentRight);
    _cards=[NSMutableArray array];NSMutableArray* photos=[NSMutableArray array];
    for(int i=0;i<_lens.cards.count;i++){
        NSNumber* f=_lens.cards[i];
        NSString* title=_lens.names[i];
        NSString* tip=[NSString stringWithFormat:@"%@    %@    ·    Frame %d",title,timecode(f.intValue),f.intValue];
        HoverButton* b=action(_bar,self,@selector(jump:),nil,title,tip,i);
        b.slide=readImage([NSString stringWithFormat:@"%02d-mini.jpg",i+1]);
        NSImage* cover=readImage([NSString stringWithFormat:@"%02d-light.jpg",i+1]);
        if(!cover||!b.slide)@throw [NSException exceptionWithName:@"Missing photograph" reason:title userInfo:nil];
        [photos addObject:cover];[_cards addObject:b];
    }
    _covers=photos.copy;
}
-(void)makeFilm{
    NSURL* url=[NSURL fileURLWithPath:resource(@"Film.mp4")];
    _player=[AVPlayer playerWithURL:url];_player.actionAtItemEnd=AVPlayerActionAtItemEndPause;
    _player.automaticallyWaitsToMinimizeStalling=NO;
    _player.muted=qa;
    _stage.screen=[AVPlayerLayer playerLayerWithPlayer:_player];
    _stage.screen.videoGravity=AVLayerVideoGravityResizeAspect;
    _stage.screen.hidden=YES;[_stage.layer addSublayer:_stage.screen];
    __weak MIRScreen* weak=self;
    _ending=[NSNotificationCenter.defaultCenter addObserverForName:AVPlayerItemDidPlayToEndTimeNotification object:_player.currentItem queue:NSOperationQueue.mainQueue usingBlock:^(NSNotification* n){
        MIRScreen* s=weak;if(!s||!s->_movie)return;
        s->_exhausted=YES;
        [s freezeAt:2160];[s reveal];[s message:@"End of film     ·     Space to replay" for:5.4];
    }];
}
-(void)begin{
    if(_begun)return;
    _begun=YES;
    self.window.delegate=self;self.window.acceptsMouseMovedEvents=YES;
    [self.window makeFirstResponder:_stage];
    [self mouseActivity];_previous=CACurrentMediaTime();
    __weak MIRScreen* weak=self;
    _pulse=[NSTimer timerWithTimeInterval:1./60. repeats:YES block:^(NSTimer* t){[weak pulse];}];
    _pulse.tolerance=.0009;[NSRunLoop.mainRunLoop addTimer:_pulse forMode:NSRunLoopCommonModes];
    [_lens build];[self layoutSubtreeIfNeeded];
}
-(void)dealloc{[_pulse invalidate];if(_ending)[NSNotificationCenter.defaultCenter removeObserver:_ending];}
-(void)windowWillClose:(NSNotification*)n{[_pulse invalidate];[_player pause];}
-(void)windowDidResignKey:(NSNotification*)n{[_lens clear];}
-(void)windowDidResignMain:(NSNotification*)n{[_lens clear];}
-(void)windowDidResize:(NSNotification*)n{self.needsLayout=YES;}
-(void)windowDidEnterFullScreen:(NSNotification*)n{_fs.image=symbol(@"arrow.down.right.and.arrow.up.left",@"Leave full screen",15);self.needsLayout=YES;}
-(void)windowDidExitFullScreen:(NSNotification*)n{_fs.image=symbol(@"arrow.up.left.and.arrow.down.right",@"Full screen",15);[self reveal];self.needsLayout=YES;}
-(BOOL)full{return self.window.styleMask&NSWindowStyleMaskFullScreen;}
-(void)layout{
    [super layout];
    CGFloat w=NSWidth(self.bounds),h=NSHeight(self.bounds);
    CGFloat edge=w<960?16:23,topH=w<930?46:54;
    CGFloat unit=(w-2*(edge-3))/MAX(1.,double(_lens.cards.count));
    CGFloat cardH=MIN(74,MAX(32,round((unit-7)*67/160.+7)));
    CGFloat stripY=w<930?10:17;
    CGFloat controls=stripY+cardH+4;
    CGFloat barH=controls+(w<930?75:87);
    BOOL hidden=_hide||_autoHide;
    _top.hidden=_bar.hidden=hidden;
    _stage.layer.cornerRadius=0.;
    CGRect area=hidden?self.bounds:NSMakeRect(0,topH,w,MAX(50,h-barH-topH));
    place(_stage,fitScreen(area));
    self.layer.backgroundColor=(hidden?NSColor.blackColor:night()).CGColor;
    if(hidden)return;
    place(_top,rect(0,0,w,topH));
    CGFloat tx=([self full]?edge:88),y=topH/2;
    place(_title,rect(tx,y-9,65,20));
    _subtitle.hidden=w<852;
    place(_subtitle,rect(tx+68,y-9,130,22));
    CGFloat tw=w<940?218:248;
    place(_tabs,rect((w-tw)/2,y-16,tw,32));
    CGFloat mid=tw*.388;
    place(_modes[0],rect(1,1,(tw-mid)/2-1,30));
    place(_modes[1],rect((tw-mid)/2,1,mid,30));
    place(_modes[2],rect((tw+mid)/2,1,(tw-mid)/2-1,30));
    place(_help,rect(w-edge-26,y-16,32,32));place(_save,rect(w-edge-66,y-16,32,32));
    place(_reset,rect(w-edge-106,y-16,32,32));
    place(_bar,rect(0,h-barH,w,barH));
    for(int i=0;i<_lens.cards.count;i++)place(_cards[i],rect(edge-3+i*unit+.5,stripY,unit-1,cardH));
    CGFloat a=barH-(w<930?20:25);
    place(_back,rect(edge-6,a-15,30,30));
    place(_play,rect(edge+29,a-17,34,34));
    place(_forward,rect(edge+68,a-15,30,30));
    place(_time,rect(edge+104,a-8,67,17));
    place(_line,rect(edge+179,a-15,w-2*edge-385,30));
    place(_end,rect(w-edge-202,a-8,68,17));
    place(_start,rect(w-edge-117,a-16,32,32));
    place(_audio,rect(w-edge-74,a-16,32,32));
    place(_fs,rect(w-edge-28,a-16,32,32));
    CGFloat ty=controls+16;
    CGFloat twName=ceil(MAX(_cardName.intrinsicContentSize.width,[_cardName.stringValue sizeWithAttributes:@{NSFontAttributeName:_cardName.font}].width))+12.;
    place(_cardName,rect(edge,ty-14,twName+3,31));
    place(_number,rect(edge+twName+9,ty-8,153,18));
    place(_hints,rect(edge+twName+155,ty-7,w-2*edge-twName-155,19));
}
-(void)updateTrackingAreas{
    if(_track)[self removeTrackingArea:_track];
    _track=[[NSTrackingArea alloc]initWithRect:NSZeroRect options:NSTrackingMouseMoved|NSTrackingInVisibleRect|NSTrackingActiveInKeyWindow owner:self userInfo:nil];
    [self addTrackingArea:_track];[super updateTrackingAreas];
}
-(void)mouseMoved:(NSEvent*)event{[self mouseActivity];}
-(void)mouseActivity{
    _activity=CACurrentMediaTime();
    if(_autoHide){_autoHide=NO;self.needsLayout=YES;}
}
-(void)reveal{_hide=_autoHide=NO;self.needsLayout=YES;[self mouseActivity];}
-(void)clean:(id)sender{
    if(_autoHide){[self reveal];return;}
    _hide=!_hide;self.needsLayout=YES;[self mouseActivity];[self.window makeFirstResponder:_stage];
}
-(void)message:(NSString*)newText for:(double)seconds{
    _notice=newText;_until=CACurrentMediaTime()+seconds;
    [self refreshControls];
}
-(void)refreshControls{
    _line.mark=_frame;
    _time.stringValue=timecode(_frame);
    int previous=-1,selected=-1;
    for(int i=0;i<_lens.cards.count;i++){
        int stamp=_lens.cards[i].intValue;
        if(stamp==_frame)selected=i;
        if(_cards[i].picked)previous=i;
    }
    if(previous!=selected){
        if(previous!=-1)_cards[previous].picked=NO;
        if(selected!=-1)_cards[selected].picked=YES;
    }
    NSString* name=selected>=0?_lens.names[selected]:_lens.titles[[_lens cutAt:_frame]-1];
    if(![name isEqualToString:_cardName.stringValue]){_cardName.stringValue=name;self.needsLayout=YES;}
    BOOL altered=_lens.modified&&_frame==_lens.frame;
    NSString* status=[NSString stringWithFormat:@"F %04d",_frame];
    if(!_movie&&!_scrubbing)status=[status stringByAppendingFormat:@"    ·    %.1f mm",_lens.millimeters];
    _number.stringValue=status;
    NSString* hint=@"";
    if(_lens.saving)hint=@"Rendering your 5K photograph…";
    else if(_notice.length&&CACurrentMediaTime()<_until)hint=_notice;
    else if(_movie)hint=@"Pause to explore this exact frame in 3D";
    else if(_scrubbing)hint=@"Release to enter the set";
    else if(_lens.loading)hint=@"Opening the 3D city…";
    else if(_stage.mode==1)hint=self.bounds.size.width<925?@"Drag the line to compare":@"Drag the line to compare    ·    Drag either side to orbit";
    else if(altered)hint=self.bounds.size.width<925?@"W A S D   Fly      R   Reset":@"W A S D   Fly      Q E   Height      R   Reset";
    else if(self.bounds.size.width<1010)hint=@"Drag to orbit    ·    Scroll to move";
    else hint=@"Drag to orbit     ·     Scroll to move     ·     W A S D to fly";
    _hints.stringValue=hint;
    NSString* label=_movie?@"Pause":@"Play";
    if(![_play.title isEqualToString:label]){
        _play.title=label;_play.accessibilityLabel=label;
        _play.toolTip=_movie?@"Pause and explore this frame    Space":@"Play from here    Space";
        _play.image=symbol(_movie?@"pause.fill":@"play.fill",label,15);
        _play.needsDisplay=YES;
    }
    for(int i=0;i<3;i++){
        BOOL active=i==_stage.mode&&!_movie&&!_scrubbing;
        if(active!=_modes[i].picked)_modes[i].picked=active;
    }
}
-(void)pulse{
    double now=CACurrentMediaTime(),dt=now-_previous;_previous=now;
    if(_until&&now>=_until){_until=0;_notice=nil;[self refreshControls];}
    if(_movie){
        if(!_waiting){
            CMTime t=_player.currentTime;
            if(CMTIME_IS_NUMERIC(t)){
                int frame=clampFrame(1+CMTimeConvertScale(t,24,kCMTimeRoundingMethod_RoundTowardNegativeInfinity).value);
                if(frame!=_frame){_frame=frame;[self refreshControls];}
            }
            if(_stage.screen.readyForDisplay&&!_stage.inFilm)_stage.inFilm=YES;
        }
        if(!_hide&&!_autoHide&&[self full]&&now-_activity>2.6&&!_guide.shown){
            _autoHide=YES;self.needsLayout=YES;
        }
        return;
    }
    if(_scrubbing)return;
    if(!qa&&!(_stage.window.occlusionState&NSWindowOcclusionStateVisible))return;
    [_lens update:dt reduced:stillUI()];
    [_lens renderAtWidth:NSWidth(_stage.bounds)*self.window.backingScaleFactor];
}
-(void)cover:(int)index{
    _stage.inFilm=NO;
    [_stage showImages:_covers[index] clay:nil];
    _progress=-1;_showing=-1;
}
-(void)freezeAt:(int)f{
    ++_revision;[_player pause];_movie=_scrubbing=_waiting=NO;_notice=nil;
    _frame=clampFrame(f);
    if(_frame<2160)_exhausted=NO;
    [_lens mark:_frame];
    if(_autoHide)[self reveal];
    [self mouseActivity];[self refreshControls];
}
-(void)beginMovie:(int)frame{
    if(_player.status==AVPlayerStatusFailed){[self message:@"Film unavailable" for:5];return;}
    [self mouseActivity];[_lens clear];_notice=nil;
    _movie=YES;_waiting=YES;_exhausted=_scrubbing=NO;_frame=clampFrame(frame);
    NSInteger revision=++_revision;
    [self.window makeFirstResponder:_stage];
    [_player pause];
    [self refreshControls];
    [_player seekToTime:CMTimeMake(_frame-1,24) toleranceBefore:kCMTimeZero toleranceAfter:kCMTimeZero completionHandler:^(BOOL yes){
        dispatch_async(dispatch_get_main_queue(),^{
            if(self->_revision!=revision||!self->_movie)return;
            self->_waiting=NO;
            if(!yes){[self freezeAt:self->_frame];[self message:@"Couldn’t start playback" for:4];return;}
            self->_stage.inFilm=YES;[self->_player play];
        });
    }];
}
-(void)timelineTo:(int)f{
    [self freezeAt:f];
    NSInteger idx=[_lens.cards indexOfObject:@(_frame)];
    if(idx!=NSNotFound)[self cover:(int)idx];
    [self.window makeFirstResponder:_stage];
}
-(void)toggle:(id)sender{
    if(_movie){
        int f=_frame;
        CMTime t=_player.currentTime;
        if(!_waiting&&CMTIME_IS_NUMERIC(t))f=clampFrame(1+CMTimeConvertScale(t,24,kCMTimeRoundingMethod_RoundTowardNegativeInfinity).value);
        [self freezeAt:f];
    }else [self beginMovie:(_exhausted||_frame>=2160)?1:_frame];
}
-(void)home:(id)sender{[self timelineTo:1];}
-(void)restart:(id)sender{[self beginMovie:1];}
-(void)jump:(id)sender{[self timelineTo:_lens.cards[[sender tag]].intValue];}
-(void)step:(id)sender{[self timelineTo:[_lens next:(int)[sender tag] from:_frame]];}
-(void)byFrame:(id)sender{[self timelineTo:_frame+(int)[sender tag]];}
-(void)scrub:(int)frame done:(BOOL)done{
    [_player pause];_waiting=_movie=NO;_frame=frame;_notice=nil;_scrubbing=YES;_exhausted=NO;
    [self mouseActivity];[_lens clear];_stage.inFilm=YES;[self refreshControls];
    NSInteger revision=++_revision;
    [_player seekToTime:CMTimeMake(frame-1,24) toleranceBefore:kCMTimeZero toleranceAfter:kCMTimeZero completionHandler:^(BOOL ok){
        if(!done)return;
        dispatch_async(dispatch_get_main_queue(),^{
            if(revision==self->_revision)[self timelineTo:frame];
        });
    }];
}
-(void)selectMode:(id)sender{
    if(_movie||_scrubbing)[self freezeAt:_frame];
    _stage.mode=(int)[sender tag];if(_stage.mode==1&&(_stage.split<.02||_stage.split>.98))_stage.split=.5;
    [self mouseActivity];[self.window makeFirstResponder:_stage];_notice=nil;[self refreshControls];
}
-(void)resetView:(id)sender{
    [self timelineTo:_frame];_stage.split=.5;
    [self message:@"Original film camera" for:1.5];
}
-(void)mute:(id)sender{
    _mute=!_mute;_player.muted=qa||_mute;_audio.image=symbol(_mute?@"speaker.slash.fill":@"speaker.wave.2.fill",_mute?@"Unmute":@"Mute",18);
    _audio.accessibilityLabel=_mute?@"Unmute":@"Mute";
    _audio.toolTip=_mute?@"Unmute the film    M":@"Mute soundtrack    M";
    _audio.needsDisplay=YES;[self mouseActivity];
}
-(void)fullscreen:(id)sender{[self.window toggleFullScreen:sender];}
-(void)prepareInput{
    if(_movie||_scrubbing)[self freezeAt:_frame];
    _notice=nil;[self mouseActivity];[self.window makeFirstResponder:_stage];
}
-(void)track:(NSPoint)d width:(CGFloat)w mode:(int)m{[self prepareInput];[_lens drag:d width:w mode:m];}
-(void)roll:(CGFloat)d{[self prepareInput];[_lens roll:d];}
-(void)zoom:(CGFloat)d{[self prepareInput];[_lens zoom:d];}
-(void)flagsChanged:(NSEvent*)e{[_lens flags:e.modifierFlags];}
-(BOOL)press:(NSEvent*)e down:(BOOL)down{
    NSString* letters=e.charactersIgnoringModifiers.lowercaseString;
    int key=letters.length?[letters characterAtIndex:0]:-1;
    if(down&&e.modifierFlags&(NSEventModifierFlagCommand|NSEventModifierFlagControl))return NO;
    if(key>0&&key<128&&strchr("wasdqe",key)){
        if(down)[self prepareInput];
        [_lens flags:e.modifierFlags];
        [_lens setKey:key on:down];return YES;
    }
    if(!down)return NO;
    [self mouseActivity];
    if(e.keyCode==123||e.keyCode==124){
        int sign=e.keyCode==123?-1:1;
        [self timelineTo:(e.modifierFlags&NSEventModifierFlagOption)?_frame+sign:[_lens next:sign from:_frame]];return YES;
    }
    if(key==','||key=='.'){[self timelineTo:_frame+(key==','?-1:1)];return YES;}
    if(e.isARepeat)return YES;
    if(e.keyCode==53){
        if(_hide||_autoHide)[self reveal];
        else if(self.full)[self.window toggleFullScreen:nil];else [self resetView:self];
        return YES;
    }
    if(e.keyCode==49){if(e.modifierFlags&NSEventModifierFlagShift)[self restart:self];else [self toggle:self];return YES;}
    if(key=='c'||key=='g'||key=='l'){[self selectMode:_modes[key=='l'?0:key=='g'?2:1]];return YES;}
    if(key=='r'){[self resetView:self];return YES;}
    if(key=='h'){[self clean:self];return YES;}
    if(key=='f'){[self fullscreen:self];return YES;}
    if(key=='0'||e.keyCode==115){[self home:self];return YES;}
    if(key=='m'){[self mute:self];return YES;}
    if(key=='?'||key=='/'){[self showHelp:self];return YES;}
    if(key=='+'||key=='='||key=='-'){[self zoom:key=='-'?-.092:.092];return YES;}
    return NO;
}
-(void)keyDown:(NSEvent*)e{if(![self press:e down:YES])[super keyDown:e];}
-(void)keyUp:(NSEvent*)e{if(![self press:e down:NO])[super keyUp:e];}
-(void)saveOptions:(id)sender{
    [_lens clear];
    NSMenu* list=[[NSMenu alloc]initWithTitle:@"Export"];
    for(NSArray* opt in @[@[@"Save 5K photograph…",@"save:",@"s"],@[@"Save camera for Blender…",@"saveCamera:",@"S"]]){
        NSMenuItem *m=[list addItemWithTitle:opt[0] action:NSSelectorFromString(opt[1]) keyEquivalent:opt[2]];m.target=self;
    }
    [list popUpMenuPositioningItem:nil atLocation:NSMakePoint(-125,_save.bounds.size.height+4) inView:_save];
}
-(void)saveView:(BOOL)camera{
    if(_movie||_scrubbing)[self freezeAt:_frame];
    [_lens clear];[self reveal];
    if(!camera&&_lens.loading){[self message:@"The 3D city is still opening" for:2];return;}
    if(!camera&&_lens.saving){[self message:@"A 5K render is already in progress" for:3];return;}
    NSSavePanel* s=NSSavePanel.savePanel;
    s.canCreateDirectories=YES;
    s.title=camera?@"Save camera for Blender":@"Save 5K photograph";
    s.allowedContentTypes=@[camera?UTTypeJSON:UTTypePNG];
    s.nameFieldStringValue=[NSString stringWithFormat:@"Mirador %04d.%@",_frame,camera?@"json":@"png"];
    s.message=camera?@"Use Import view in Blender’s Hilo panel to add this camera at the same moment.":@"Render the current angle and lighting at 5120 × 2144 pixels. Compare includes both sides of the divider.";
    [s beginSheetModalForWindow:self.window completionHandler:^(NSModalResponse a){
        if(a!=NSModalResponseOK)return;
        if(camera){
            NSError* error=nil;
            if(![self->_lens.viewData writeToURL:s.URL options:NSDataWritingAtomic error:&error]){
                [self presentError:error];return;
            }
            [self message:@"Camera saved for Blender" for:4];
        }else{
            CGFloat split=self->_stage.mode==2?1:self->_stage.mode==0?0:self->_stage.split;
            [self->_lens printTo:s.URL split:split completion:^(BOOL ok){
                [self message:ok?@"Saved 5K photograph":@"Couldn’t write this file. Try a different folder." for:4];
            }];
            [self refreshControls];
        }
    }];
}
-(void)save:(id)sender{[self saveView:NO];}
-(void)saveCamera:(id)sender{[self saveView:YES];}
-(void)showHelp:(id)sender{
    if(_guide.shown){[_guide close];return;}
    [_lens clear];[self reveal];[self layoutSubtreeIfNeeded];
    NSViewController* vc=[NSViewController new];
    NSArray* keys=@[@[@"Space",@"Play or enter the set"],@[@"Shift  Space",@"Play from the first frame"],
                   @[@"←   →",@"Jump between photographs"],@[@",   .",@"Step one frame"],@[@"Drag",@"Orbit the subject"],
                   @[@"Option  drag",@"Look around"],@[@"Shift  drag",@"Pan across the set"],@[@"Scroll   /   pinch",@"Move closer   /   zoom the lens"],
                   @[@"W  A  S  D",@"Fly around"],@[@"Q   E",@"Move down or up"],@[@"Shift   /   Option",@"Fly faster or more slowly"],
                   @[@"L   C   G",@"Light, compare or clay"],@[@"R",@"Reset the camera"],@[@"H   /   F",@"Hide controls   /   full screen"],
                   @[@"⌘ S   /   ⇧ ⌘ S",@"Save 5K still   /   Blender view"]];
    CGFloat h=81+24*keys.count;
    NSView* panel=[[NSView alloc]initWithFrame:NSMakeRect(0,0,378,h)];
    vc.view=panel;
    place(label(panel,@"Inside the shot",roman(25),NSColor.labelColor),rect(22,h-46,272,30));
    int i=0;
    for(NSArray* row in keys){
        CGFloat y=h-76-i++*24;
        place(label(panel,row[0],plain(12.5),NSColor.secondaryLabelColor),rect(22,y,130,18));
        place(label(panel,row[1],[NSFont systemFontOfSize:13.3],NSColor.labelColor),rect(151,y,221,18));
    }
    _guide=[NSPopover new];_guide.animates=!stillUI();_guide.contentViewController=vc;
    _guide.behavior=NSPopoverBehaviorTransient;_guide.appearance=self.window.appearance;
    [_guide showRelativeToRect:_help.bounds ofView:_help preferredEdge:NSRectEdgeMaxY];
}
-(void)credits:(id)sender{
    NSAlert* box=[NSAlert new];
    box.messageText=@"El hilo de oro";
    box.informativeText=@"An independent fan film inspired by Disney and Pixar’s Coco. The guitar plays phrases from “Remember Me” by Kristen Anderson-Lopez and Robert Lopez. The city and the performers are rendered in Luz.";
    NSScrollView* scroll=[[NSScrollView alloc]initWithFrame:NSMakeRect(0,0,463,245)];
    scroll.hasVerticalScroller=YES;scroll.drawsBackground=NO;
    NSTextView* t=[[NSTextView alloc]initWithFrame:NSMakeRect(0,0,446,2000)];
    t.horizontallyResizable=NO;t.verticallyResizable=YES;t.textContainer.widthTracksTextView=YES;
    t.editable=NO;t.selectable=YES;t.backgroundColor=NSColor.clearColor;
    t.string=[NSString stringWithContentsOfFile:resource(@"Credits.txt") encoding:NSUTF8StringEncoding error:nil];
    t.font=[NSFont systemFontOfSize:12.5];t.textColor=NSColor.labelColor;
    scroll.documentView=t;box.accessoryView=scroll;
    [box beginSheetModalForWindow:self.window completionHandler:nil];
}
#include "QA.h"
@end

static NSMenu* submenu(NSMenu* host,NSString* name){
    NSMenu* sub=[[NSMenu alloc]initWithTitle:name];NSMenuItem* item=[NSMenuItem new];[host addItem:item];item.submenu=sub;
    return sub;
}
static NSMenuItem* add(NSMenu* menu,id target,NSString* title,SEL selector,NSString* key,NSInteger tag=0){
    NSMenuItem* item=[menu addItemWithTitle:title action:selector keyEquivalent:key];
    item.target=target;item.tag=tag;return item;
}
static void menuBar(MIRScreen* stage){
    NSMenu* m=[NSMenu new];NSMenu* app=submenu(m,@"Mirador");
    add(app,NSApp,@"About Mirador",@selector(orderFrontStandardAboutPanel:),@"");
    add(app,stage,@"Film and music credits",@selector(credits:),@"");
    [app addItem:NSMenuItem.separatorItem];
    add(app,NSApp,@"Hide Mirador",@selector(hide:),@"h");
    add(app,NSApp,@"Hide Others",@selector(hideOtherApplications:),@"h").keyEquivalentModifierMask=NSEventModifierFlagOption|NSEventModifierFlagCommand;
    add(app,NSApp,@"Show All",@selector(unhideAllApplications:),@"");
    [app addItem:NSMenuItem.separatorItem];add(app,NSApp,@"Quit Mirador",@selector(terminate:),@"q");
    NSMenu* file=submenu(m,@"File");
    add(file,stage,@"Save 5K Photograph…",@selector(save:),@"s");
    add(file,stage,@"Save Camera for Blender…",@selector(saveCamera:),@"s").keyEquivalentModifierMask=NSEventModifierFlagShift|NSEventModifierFlagCommand;
    [file addItem:NSMenuItem.separatorItem];add(file,nil,@"Close",@selector(performClose:),@"w");
    NSMenu* film=submenu(m,@"Film");
    add(film,stage,@"Play or Pause",@selector(toggle:),@"");
    add(film,stage,@"Play from Start",@selector(restart:),@"");
    add(film,stage,@"First Frame",@selector(home:),@"");
    add(film,stage,@"Mute or Unmute",@selector(mute:),@"");
    [film addItem:NSMenuItem.separatorItem];
    add(film,stage,@"Previous Frame",@selector(byFrame:),@"",-1);
    add(film,stage,@"Next Frame",@selector(byFrame:),@"",1);
    NSMenu* camera=submenu(m,@"Camera");
    add(camera,stage,@"Previous Photograph",@selector(step:),@"[",-1);
    add(camera,stage,@"Next Photograph",@selector(step:),@"]",1);
    add(camera,stage,@"Original Camera",@selector(resetView:),@"r");
    [camera addItem:NSMenuItem.separatorItem];
    add(camera,stage,@"Light",@selector(selectMode:),@"1",0);
    add(camera,stage,@"Compare",@selector(selectMode:),@"2",1);
    add(camera,stage,@"Clay",@selector(selectMode:),@"3",2);
    NSMenu* view=submenu(m,@"View");
    add(view,stage,@"Hide or Show Controls",@selector(clean:),@"\\");
    add(view,stage,@"Toggle Full Screen",@selector(fullscreen:),@"f").keyEquivalentModifierMask=NSEventModifierFlagControl|NSEventModifierFlagCommand;
    NSMenu* window=submenu(m,@"Window");NSApp.windowsMenu=window;
    add(window,nil,@"Minimize",@selector(performMiniaturize:),@"m");
    add(window,nil,@"Zoom",@selector(performZoom:),@"");
    NSMenu* help=submenu(m,@"Help");add(help,stage,@"Playback and Camera Controls",@selector(showHelp:),@"?");
    add(help,stage,@"Film and Music Credits",@selector(credits:),@"");
    NSApp.mainMenu=m;
}
@interface MiradorApp:NSObject<NSApplicationDelegate>
@end
@implementation MiradorApp{
    NSWindow* _window;
    MIRScreen* _viewer;
}
-(void)applicationDidFinishLaunching:(NSNotification*)n{
    NSRect desktop=(NSScreen.mainScreen?:NSScreen.screens.firstObject).visibleFrame;
    CGFloat w=MIN(1416.,MIN(desktop.size.width-54.,(desktop.size.height-204.)/0.455));
    w=MAX(w,788);
    CGFloat h=round(w*67/160+163+(w*.034));
    if(qa){w=1280;h=round(w*67/160+209);}
    NSRect frame=rect(126,128,w,h);
    _window=[[NSWindow alloc]initWithContentRect:frame styleMask:NSWindowStyleMaskTitled|NSWindowStyleMaskClosable|NSWindowStyleMaskMiniaturizable|NSWindowStyleMaskResizable|NSWindowStyleMaskFullSizeContentView backing:NSBackingStoreBuffered defer:NO];
    _window.titlebarAppearsTransparent=YES;_window.titleVisibility=NSWindowTitleHidden;
    _window.releasedWhenClosed=NO;_window.title=@"Mirador — El hilo de oro";
    _window.contentMinSize=NSMakeSize(768,498);
    _window.appearance=[NSAppearance appearanceNamed:NSAppearanceNameDarkAqua];
    _window.collectionBehavior=NSWindowCollectionBehaviorFullScreenPrimary;
    _window.backgroundColor=night();
    _viewer=[[MIRScreen alloc]initWithFrame:NSMakeRect(0,0,w,h)];_window.contentView=_viewer;
    if(!qa){menuBar(_viewer);[_window center];[_window makeKeyAndOrderFront:nil];[NSApp activateIgnoringOtherApps:YES];}
    [_viewer begin];if(qa)[_viewer runTests];
}
-(BOOL)applicationShouldTerminateAfterLastWindowClosed:(NSApplication*)sender{return YES;}
@end
int main(int argc,char** argv){@autoreleasepool{
    qa=argc>2&&!strcmp(argv[1],"--test");
    if(qa)reportDir=[[NSString stringWithUTF8String:argv[2]]stringByStandardizingPath];
    [NSApplication sharedApplication];[NSApp setActivationPolicy:qa?NSApplicationActivationPolicyAccessory:NSApplicationActivationPolicyRegular];
    __attribute__((objc_precise_lifetime)) MiradorApp* delegate=[MiradorApp new];NSApp.delegate=delegate;
    [NSApp run];(void)delegate;return 0;
}}
