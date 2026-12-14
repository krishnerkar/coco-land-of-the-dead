// A tiny enamel carriage, drawn directly at the resolution of the icon set.
#import <Cocoa/Cocoa.h>
#include <math.h>
#include <random>

static NSColor* c(int ink,double a=1){
    return [NSColor colorWithSRGBRed:((ink>>16)&255)/255. green:((ink>>8)&255)/255. blue:(ink&255)/255. alpha:a];
}
static NSBezierPath* rounded(CGRect r,CGFloat radius){return [NSBezierPath bezierPathWithRoundedRect:r xRadius:radius yRadius:radius];}
static void wash(NSBezierPath* f,NSArray<NSColor*>* colors,CGFloat angle=90){
    NSGradient* g=[[NSGradient alloc]initWithColors:colors];
    [g drawInBezierPath:f angle:angle];
}
static void haze(double x,double y,double r,int ink,double a){
    NSGradient *g=[[NSGradient alloc]initWithStartingColor:c(ink,a) endingColor:c(ink,0)];
    [g drawFromCenter:NSMakePoint(x,y) radius:0 toCenter:NSMakePoint(x,y) radius:r options:0];
}
static void dot(double x,double y,double r,NSColor* ink){
    [ink setFill];[[NSBezierPath bezierPathWithOvalInRect:NSMakeRect(x-r,y-r,2*r,2*r)]fill];
}
static void line(double x,double y,double xx,double yy,double w,NSColor* ink){
    NSBezierPath* p=[NSBezierPath bezierPath];[p moveToPoint:NSMakePoint(x,y)];[p lineToPoint:NSMakePoint(xx,yy)];p.lineWidth=w;
    p.lineCapStyle=NSLineCapStyleRound;[ink setStroke];[p stroke];
}
static void edge(NSBezierPath* p,double w,NSColor* ink){p.lineWidth=w;[ink setStroke];[p stroke];}
static void tile(double x,double y,double w,double h,double r,NSColor* ink){[ink setFill];[rounded(NSMakeRect(x,y,w,h),r)fill];}
static void glint(double x,double y,double r){
    NSBezierPath* p=[NSBezierPath bezierPath];
    for(int i=0;i<8;i++){
        double a=i*M_PI/4;CGFloat rad=i%2?r*.23:r;
        NSPoint v=NSMakePoint(x+cos(a)*rad*.73,y+sin(a)*rad);
        if(!i)[p moveToPoint:v];else [p lineToPoint:v];
    }
    [p closePath];[c(0xFFF3BF)setFill];[p fill];haze(x,y,r*1.6,0xffd56d,.32);
}
static void paint(){
    auto plate=rounded(CGRectMake(100,100,824,824),188);
    NSShadow* shadow=[NSShadow new];shadow.shadowColor=c(0x12091b,.48);
    shadow.shadowOffset=NSMakeSize(0,-9);shadow.shadowBlurRadius=15;
    [NSGraphicsContext saveGraphicsState];[shadow set];[c(0x150834)setFill];[plate fill];[NSGraphicsContext restoreGraphicsState];
    [NSGraphicsContext saveGraphicsState];[plate addClip];
    wash(plate,@[c(0x381A4B),c(0x673774),c(0x372676),c(0x130F43),c(0x0B102D)]);
    haze(696,381,478,0xff6086,.48);haze(313,571,333,0x6678ff,.9);haze(793,762,209,0x5040bb,.34);
    std::mt19937 gen(76312);auto rand01=[&](){return gen()/4294967296.;};
    for(int i=0;i<175;i++){
        double x=92+rand01()*845,y=448+rand01()*490,r=rand01()*3.1;
        dot(x,y,r,c(0xFFE5AE,rand01()*.8));
    }
    for(int j=0;j<3;j++){
        for(double x=54;x<965;){
            double w=34+rand01()*82;
            double y=101+rand01()*(303-j*83)+fabs(x-484)*.17;
            int ink=j==0?0x49377D:j==1?0x261C54:0x1A143E;
            tile(x,60,w,y-60,5,c(ink,.95));
            if(rand01()>.4){
                dot(x+w*.5,y,.43*w,c(ink));
                line(x+w*.5,y+.37*w,x+w*.5,y+.69*w,5,c(ink));
                dot(x+w*.5,y+.69*w,4,c(0xFFCB7A));
            }
            for(double h=y-22;h>=107;h-=26)for(double a=x+13;a<x+w-9;a+=24){
                if(rand01()<.36)continue;
                auto light=rand01();
                double opacity=.35+rand01()*.63;
                int lamp=light<.33?0xFBB057:light<.55?0x95E6F9:light<.67?0xFF7C75:0xffe795;
                tile(a-4,h-6,9,14,2,c(lamp,opacity));haze(a,h,17,lamp,opacity*.4);
            }
            x+=w-1;
        }
    }
    line(0,635,1024,881,22,c(0x100d2f));line(0,643,1024,889,7,c(0xffe5a8));
    line(0,604,1024,850,7,c(0x271b4b));line(0,609,1024,855,3,c(0xE8A684));
    // Cable truck and forged suspension.
    for(int j=-1;j<=1;j+=2){double x=512+j*67,y=771+j*16;dot(x,y,32,c(0x130E29));dot(x,y,24,c(0xffca73));dot(x,y,14,c(0x7E292B));}
    line(434,728,591,765,28,c(0x1E102E));line(434,728,591,765,17,c(0xfbb45e));
    line(508,740,508,633,47,c(0x1c0f2c));line(508,742,508,637,28,c(0xfcb55f));line(500,740,500,638,5,c(0xfff5af));
    tile(431,643,155,37,16,c(0xf7aa4c));
    [NSGraphicsContext saveGraphicsState];
    NSShadow* cast=[NSShadow new];cast.shadowBlurRadius=42;cast.shadowOffset=NSMakeSize(0,-18);cast.shadowColor=c(0x130528,.93);[cast set];
    auto cabin=rounded(NSMakeRect(246,234,530,428),106);
    [c(0x300b28)setFill];[cabin fill];[NSGraphicsContext restoreGraphicsState];
    wash(cabin,@[c(0x52102a),c(0xBB2333),c(0xFC5143),c(0xD83828),c(0x8b1c2a)],4);
    edge(cabin,11,c(0x300B26));
    auto inner=rounded(NSMakeRect(260,254,500,392),91);edge(inner,8,c(0xFFB357));
    auto rail=rounded(NSMakeRect(289,427,441,166),30);
    wash(rail,@[c(0x6A2231),c(0x1D1334)]);edge(rail,13,c(0x581933));
    for(int j=0;j<3;j++){
        double x=294+j*148;auto p=rounded(NSMakeRect(x,428,136,161),23);
        wash(p,@[c(0xF39649),c(0xFFD66D),c(0xFFF1A0),c(0xFFFAC5)]);
        edge(p,8,c(0x9f3028));
        [NSGraphicsContext saveGraphicsState];[p addClip];
        line(x+3,427,x+111,589,30,c(0xfffeee,.28));line(x+33,416,x+157,601,10,c(0xfffdfa,.36));
        [NSGraphicsContext restoreGraphicsState];
    }
    auto roof=rounded(NSMakeRect(251,595,514,56),28);
    wash(roof,@[c(0x650f29),c(0xe84532),c(0xff9363)]);edge(roof,7,c(0x672033));
    line(273,612,748,612,9,c(0xffc164));
    line(251,398,770,398,28,c(0x85152a));line(251,406,770,406,15,c(0xffdc78));
    line(291,279,727,279,15,c(0x68112e));line(297,277,723,277,9,c(0xffb257));
    for(double x:{324.,698.}){
        dot(x,344,31,c(0x8a1628));dot(x,346,22,c(0xFFE075));dot(x,347,15,c(0xFFFBCD));haze(x,350,52,0xffbf42,.51);
    }
    // Marigold medallion with enamel leaves.
    dot(512,344,75,c(0x7c1a2e));dot(512,344,65,c(0xFEBD58));dot(512,344,58,c(0x531333));
    for(int j=0;j<10;j++){
        double a=j*M_PI/5;
        dot(512+sin(a)*35,344+cos(a)*35,14,c(0xffbd4b));
        dot(512+sin(a+.3)*19,344+cos(a+.3)*19,12,c(0xff8234));
    }
    dot(512,344,13,c(0xfff6a2));
    haze(496,544,387,0xFFCC70,.154);
    glint(239,752,48);glint(823,542,45);glint(318,830,18);glint(179,527,23);
    [NSGraphicsContext restoreGraphicsState];
    edge(plate,4,c(0xFFDCF0,.22));
}
int main(int argc,char**argv){@autoreleasepool{
    NSString* root=[NSString stringWithUTF8String:argv[1]];
    for(int n:{16,32,128,256,512})for(int scale:{1,2}){@autoreleasepool{
        int s=n*scale;
        NSBitmapImageRep* im=[[NSBitmapImageRep alloc]initWithBitmapDataPlanes:NULL pixelsWide:s pixelsHigh:s bitsPerSample:8 samplesPerPixel:4 hasAlpha:YES isPlanar:NO colorSpaceName:NSCalibratedRGBColorSpace bytesPerRow:0 bitsPerPixel:0];
        auto ctx=[NSGraphicsContext graphicsContextWithBitmapImageRep:im];
        [NSGraphicsContext saveGraphicsState];NSGraphicsContext.currentContext=ctx;
        auto tx=NSAffineTransform.transform;[tx scaleBy:s/1024.];[tx concat];paint();
        [NSGraphicsContext restoreGraphicsState];
        NSString* file=[NSString stringWithFormat:@"icon_%dx%d%@.png",n,n,scale==2?@"@2x":@""];
        if(![[im representationUsingType:NSBitmapImageFileTypePNG properties:@{}]writeToFile:[root stringByAppendingPathComponent:file]atomically:YES])return 1;
    }}return 0;
}}
