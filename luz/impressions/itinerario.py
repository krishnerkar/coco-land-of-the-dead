"""The visual score in the city's clock. The moving exposures are in metres.
The rail chase, balcony portrait and petal all use their subjects' local axes.
Angle of view is horizontal, in degrees. Eye and film motion are independent.
"""
import numpy as np
from math import sin,cos,dist,pi,sqrt
from scipy.interpolate import CubicSpline
from vuelo import ease, keys
def norm(v):return v/np.linalg.norm(v)
def local(t,a):
    # Coordinate system on the car's outside platform, with the cabin's roll.
    u=.504+(t-26.674)*4.4/250.6035375
    o=np.array([169+236*u,-153+66*u,208+26*u-4*19.9*u*(1-u)])
    x=norm(np.array([236.,66.,0.]));z=np.array([0.,0.,1.]);y=np.cross(z,x)
    r=.018*sin((t-26.674)*1.5+.504*6.41)+.009*cos((t-26.674)*2.19+.504)
    y1=y*cos(r)+z*sin(r);z1=z*cos(r)-y*sin(r)
    return o+(a[1]-2.313)*x-a[0]*y1+(a[2]-4.009)*z1
def compose(e,q,w,roll=0,ap=.01,gain=.8,mist=1.18,glow=.87,focus=None):
    return [*e,*q,w,roll,focus or dist(e,q),ap,gain,mist,glow,1.]
def still(t,u,exposure=False):
    a=ease(u,-.522,1.033)
    e=local(t,[2.813-.616*a,-5.57+1.241*a,1.897-.149*a])
    q=local(t,[.343-.09*a,-.629+.035*a,1.464+.06*a])
    # A second lens commits this instant to a 5:4 salted-paper print.
    # In the release print the bulb flashes briefly. The tintype uses the
    # actual ambient exposure, avoiding a second highlight on the silver.
    light=0. if exposure else ease(t,24.797,24.852)*(1.-ease(t,24.852,25.132))
    return compose(e,q,33.866 if exposure else 42.7-1.67*a,-.3+.46*a,.016,1.041+1.367*light,1.952+.517*light,.919+.437*light)
PHOTO_TIME=24.986-.126
def rail(t,k):
    u=.434+t*8.5/207.329803+k/3
    a=np.array([185.,-65.,149.]);b=np.array([373.,0.,152.]);w=np.array([-6.,24.,6.5])
    o=a+u*(b-a)+4*u*(1-u)*w
    d=norm(b-a+4*(1-2*u)*w)
    y=norm(np.cross([0,0,1],d))
    z=norm(np.cross(d,y))
    return lambda x,l,h:o+d*x+y*l+z*h
trestle=keys(
 (0, 19.247, -3.487, 2.321, 4.852, -0.917, 1.765, 36.14, 1.828),
 (0.172, 14.794, -6.422, 1.609, 4.52, -0.589, 1.854, 45.15, 1.11),
 (0.37, 8.978, -9.21, 1.272, 2.976, -0.318, 2.006, 57.51, 0.183),
 (0.54, 2.764, -12.336, 2.859, 1.716, -0.091, 2.262, 62.87, -1.311),
 (0.75, -7.215, -21.468, 7.788, -0.981, 0.027, 2.991, 67.123, -2.213),
 (1, -21.076, -40.662, 15.117, -4.751, 0.21, 4.32, 69.1, -1.18))
def train(t,u):
    transform=rail(t,0)
    x,y,z,i,j,k,w,r=trestle(u)
    return compose(transform(x,y,z),transform(i,j,k),w,r,.018,.937,1.47,.876)
def moment(s):return s*6.71237989/4-.88671994
def sync(t):return (t+.88671994)*4/6.71237989
def reunion(t,u):
    # Meet his eyes over the boy's shoulder. Tilt down to the petal.
    e=[-2.126+.366*u,.119+.034*u,.817+.097*u]
    q=[1.711-.067*u,1.351-.087*u,2.033-.046*u]
    focus=dist(e,[2.042-.176*u,1.103,2.115])
    return compose(e,q,28.412+1.906*u,.479-.67*u,.022,.529,1.114,.935,focus)
close=keys(
 (.497,1.325,-.069,2.002,1.559,1.06,1.757,29.417,-1.2,.74),
 (.861,1.199,.154,2.125,1.455,1.001,1.808,25.293,-.44,.57),
 (1.156,.982,.307,2.153,1.362,.993,1.841,26.698,.247,.545),
 (1.436,.747,.285,2.106,1.173,.923,1.942,33.364,.683,.566),
 (1.742,.477,.059,1.898,.725,.887,1.763,40.771,.811,.579),
 (2.01,.301,-.251,1.625,.223,.848,1.412,44.289,.627,.638),
 (2.247,.245,-.467,1.392,-.156,.765,1.244,44.827,-.059,.588),
 (2.524,.38,-.597,1.221,-.409,.727,1.096,40.233,-.664,.571),
 (2.807,.567,-.632,1.14,-.468,.728,1.089,36.978,-.731,.525),
 (2.95,.672,-.679,1.164,-.477,.729,1.107,36.557,-.479,.512))
# In the narrow interval of contact the whole rig coasts. The movement
# continues at both sides of the edit, including fingers, embers and eyes.
from scipy.interpolate import PchipInterpolator
exchange=PchipInterpolator([0.,23.,42.,54.,62.,72.,77.],[.497,1.14,1.838,2.304,2.593,2.744,2.902])
def lift(s):
    return .034*sin(pi*np.clip((s-1.14)/.395,0.,1.))**2
def lightflight(s):
    r=np.clip((s-1.14)/(2.593-1.14),0.,1.)
    v=r*r*(3.-2.*r)
    p=np.array([1.389,.987,1.823])*(1.-v)+np.array([-.194,.729,1.0655])*v
    return p+np.array([-.287*r*(1.-r)**2,.088*sin(pi*3*r)*sin(pi*r)-.05*r*(1.-r)**2,
             .21*sin(pi*r)+.068*sin(pi*r)**2*sin(pi*3.37*r)+lift(s)])
def gift(t,u):
    s=sync(t)
    x,y,z,i,j,k,w,r,gain=close(s)
    # A damped follow. Begin the change of focus to his eyes as he
    # crosses the left edge of the frame, then let the gold settle.
    loc=lightflight(s)
    aim=np.array([i,j,k+.54*lift(s)])
    lead=loc-np.array([.015,.002,.019])
    a=ease(s,1.131,1.612)*(1.-ease(s,2.116,2.596))
    q=aim*(1.-a)+lead*a
    q[0]-=(.014+.12*ease(s,1.861,2.389))*a
    q[2]+=.049*ease(s,2.232,2.616)
    return compose([x,y,z],q,w+4.87*ease(s,1.637,2.314),r,.0048+.0021*ease(u,.59,.94),gain,1.164,.919)

# One lift from the water through the skylight. Frame 48 and the first
# aerial have coincident gate centres and the same field of view on Pepita.
# The flight basis change is evaluated in umbral.hpp for every subframe.
liftCam=keys(
 (0,  -.379,-9.612,.418, .068,10.633,80.29,-.541),
 (6,  -.557,-9.737,.508, .073,11.746,83.14,-.468),
 (11, -.647,-9.592,.737, .075,15.41,86.37,-.243),
 (17, -.707,-8.93,1.104, .077,24.07,90.824,.019),
 (21, -.698,-7.998,1.469,.081,34.79,92.686,.354),
 (25, -.617,-6.761,1.985,.079,48.915,93.24,.788),
 (29, -.459,-5.238,2.972,.076,62.76,91.613,1.157),
 (33, -.273,-3.673,4.487,.061,72.831,87.37,1.257),
 (37, -.104,-2.363,6.83,.032,78.521,83.344,.968),
 (41, -.026,-1.429,10.286,.012,80.467,78.481,.551),
 (45, 0,-.737,14.232, .002,80.883,73.091,.153),
 (48, 0,-.4024,16.275, 0,80.909723,70.86,0))
def moon(t,u):
    frame=u*48
    x,y,z,a,h,w,r=liftCam(frame)
    h=h*pi/180
    e=np.array([x,y,z]);f=np.array([cos(h)*sin(a),cos(h)*cos(a),sin(h)])
    blend=ease(frame,29.,48.)
    gain=.903-.097*ease(frame,17.,34.)+.023*blend
    return compose(e,e+12*f,w,r,.009+.001*blend,gain,1.159+.374*blend,.867-.003*blend,10.6+5.*sin(pi*u)+2.*blend)
face=keys(
 (0,-5.,31.,4., 0,.70,.36,70.86,0),
 (.14,-4.771,26.911,4.096, .047,.979,.389,68.029,.219),
 (.338,-3.227,20.106,3.426, .186,1.44,.731,62.36,-.352),
 (.564,-1.11,15.609,2.931, .365,1.833,.873,56.24,-1.424),
 (.803,2.317,13.312,2.42, .243,2.67,.749,49.76,-2.916),
 (1,5.01,10.427,2.732, .119,3.367,.574,44.627,-3.582))
def wings(t,u):
    x,y,z,i,j,k,w,r=face(u)
    near=ease(u,.243,1.081)
    return compose([x,y,z],[i,j,k],w,r,.024+.018*near,.829,1.533,.864)

wake=keys(
 (0,-7.822,-10.68,4.795,0,-.519,-.22, 79.46,-3.64),
 (.317,-6.463,-15.4,7.23,.862,1.044,-.394,77.362,-2.927),
 (.686,-2.286,-21.52,11.654,1.086,2.438,-1.641,75.401,-1.197),
 (1,.28,-25.67,16.442,.182,4.846,-4.62,73.457,.747))
def dive(t,u):
    x,y,z,i,j,k,w,r=wake(u)
    return compose([x,y,z],[i,j,k],w,r,.018,.846,1.67,.912)
def recovered(t,u):
    # A reverse movement at the end of the solo. Start with an empty seat.
    # This angle is closer to normal incidence on the curved cotton card.
    a=ease(u,-.39,1.182)
    e=[-.019-.039*a,-.026-.134*a,.213+.049*a]
    q=[-.118-.032*a,.336,.197-.014*a]
    return compose(e,q,41.48+1.91*a,.894-1.176*a,.0029,.531+.088*a,1.021,.862)
DIRECT={'doble':still,'train':train,'reunion':reunion,'gift':gift,'moon':moon,'wings':wings,'dive':dive,'answer':recovered}
