"""New plate photography, co-ordinates in the relevant 3D stage space."""
import numpy as np
from math import pi,sin,cos,atan,sqrt,hypot,dist
from scipy.interpolate import CubicSpline
def mix(t,a,b):return np.asarray(a)*(1-t)+np.asarray(b)*t
def smooth(x,a=0,b=1):
 t=min(1,max(0,(x-a)/(b-a)))
 return t*t*(3-2*t)
def keys(*a,bc='natural'):
 data=np.array(a);return CubicSpline(data[:,0],data[:,1:],bc_type=bc)
def look(e,yaw,tilt):
 return np.add(e,np.array([sin(yaw),cos(yaw),tilt])*16)
def lens(e,q,fov,roll,focus,iris,gain,fog,bloom=.924):
 return [*e,*q,fov,roll,focus,iris,gain,fog,bloom,1]
# The final dolly and the original crane share a single world clock, axis, lens and exposure.
def singer(t,u):
 a=1.-(1-u)**1.581
 f=smooth(u,-.193,1.)
 e=mix(a,[1.753,40.463,3.227],[.821,34.646,3.92])
 e[0]-=sin(pi*a)*1.107
 # Tilt tracks the singer, opening up over the audience.
 h=.074+.09*f-.034*sin(a*pi)
 yaw=.151+(.217*(1-smooth(0,-.119,.472))-.151)*f-.175*sin(pi*a)
 q=e+np.array([-sin(yaw),-cos(yaw),h])*12
 return lens(e,q,56.338+26.293*a,-1.13*a,dist(e,[0,30.817,4.131]),.0067+.0043*f,.783+.1*f,1.152+.121*f,.892)
# The camera travels backwards from the hand-off and finds the opening.
well=keys(
    (0, .472,-3.042,1.263,.076,.091,66.367,.08),
    (.218,.411,-3.119,1.319,.079,.073,65.31,.09),
    (.355,.294,-3.534,1.213,.097,.046,66.21,.01),
    (.532,-.21,-4.88,.994,.149,.089,69.873,-.52),
    (.688,-1.26,-8.261,.704,.173,.168,78.17,-.988),
    (.806,-2.091,-12.063,.517,.163,.293,89.265,-.924),
    (.917,-2.089,-14.981,.373,.114,.474,102.327,-.369),
    (1,-1.963,-16.133,.366,.069,.559,107.261,.039))
def moon(t,u):
    x,y,z,a,h,w,r=well(u)
    e=np.array([x,y,z])
    k=smooth(u,.285,1.)
    return lens(e,look(e,a,h),w,r,dist(e,[.617,.801,1.357]),.0099+.0035*k,.817-.033*k,1.027+.051*k,.891)
from vuelo import vuelo
import itinerario
DIRECT={'vuelo':vuelo,'singer':singer,**itinerario.DIRECT}
def mark(name,t,u):
 return DIRECT[name](t,u)
