"""Single 9.5 s macro crane move, in metres relative to the worktop.
Interpolate dolly and nodal pan and tilt separately. Use reciprocal focus marks
so the velocity of the blur on the glass is finite as we open onto the city."""
from math import radians as rad,sin,cos,atan,atan2,hypot,dist,pi
from scipy.interpolate import CubicSpline, PchipInterpolator
import numpy as np
def setup():
 # time, eye, sight point, angle of view, bank (in degrees)
 k=[
   (0, .0026061+.000072,-.011315,.8249, .0026061,.000678,.113,76.376,.121),
   (.8,.023,-.065,.750, .031,.001,.116,70.242,.034),
   (1.6,.102,-.18,.519, .087,.002,.119,57.4,-1.24),
   (2.38,.209,-.282,.306, .122,.002,.122,48.16,-1.72),
   (2.94,.231,-.287,.231, .126,.006,.124,44.74,-1.49),
   (3.25,.222,-.272,.222,.12,.026,.13,44.389,-1.26),
   (4.26,.127,-.221,.23,-.079,.311,.211,51.12,-.37),
   (4.86,.082,-.209,.248,-.121,.332,.191,54.06,-.019),
   (5.52,.055,-.184,.239,-.109,.339,.192,54.373,.061),
   (6.05,.093,-.143,.266,-.044,.332,.197,55.972,.32),
   (6.56,.218,-.069,.324,.417,3.822,.167,61.513,.44),
   (7.1,.402,.142,.323,.912,3.822,.164,65.7,.367),
   (8.3,.931,1.154,.283,1.159,3.822,.271,56.2,.281),
   (8.991,1.205,1.913,.264,1.105,3.822,.307,49.832,.122),
   (9.5,1.321,2.136,.251,1.094,3.822,.332,48.329,.066)]
 def transform(t,x,y,z,a,b,c,f,r):
  return (t,x,y,z,atan2(a-x,b-y),atan2(c-z,hypot(b-y,a-x)),f,r)
 return np.array([transform(*l) for l in k])
nodes=setup()
frame=CubicSpline(nodes[:,0],nodes[:,1:],bc_type='natural')
def shape(*keys):
 return PchipInterpolator(*np.array(keys).T)
aperture=shape((0,.0052),(1.63,.0058),(2.91,.0041),(3.96,.00346),(5.55,.00323),(6.85,.0053),(8.7,.0097),(9.5,.0068))
light=shape((0,.541),(2.6,.568),(4.3,.618),(5.62,.631),(7.36,.805),(9.5,.843))
diffuse=shape((0,.873),(5.35,1.163),(7.15,1.826),(9.5,2.063))
rack=shape((0,0),(3.178,0),(4.241,1),(5.723,1),(6.917,2),(7.664,2),(9.414,2),(9.5,2))
slide=shape((0,0),(.92,.948),(2.12,2.139),(2.676,2.86),(3.79,4.272),(4.681,4.942),(5.58,5.313),(6.835,5.645))
rising=shape((6.831,7.581),(7.6,8.106),(8.362,8.777),(9.092,9.318),(9.5,9.548))
def path(t,window=False):
 sec=t
 if not window:
    t=float(slide(t))
 else:
    t=float(rising(t))
 x,y,z,a,b,f,r=frame(t)
 if not window:
    # A little closer as the silver tarnishes and the light drops on the right.
    h=min(1,max(0,(sec-3.43)/3.311));h=h*h*(3-2*h)
    z+=.002*h
    f-=12.77*h
 eye=np.array([x,y,z])
 ray=np.array([sin(a)*cos(b),cos(a)*cos(b),sin(b)])
 # Focus on the strings, the portrait, the child, then on the distant towers.
 depth=max(.236,min(.73,(.122-z)/min(-.002,sin(b))))
 depth2=max(.2,np.dot([-.149,.332,.214]-eye,ray))
 depth3=max(1.054,np.dot([.763,3.82,.329]+np.array([.107,-.164,0.])*max(0,min(1,(t-7.46)*.86))-eye,ray))
 focus=1/np.interp(rack(t),[0,1,2,3],[1/depth,1/depth2,1/depth3,1/11.7])
 return [*eye,*(eye+ray*3),f,r,focus,aperture(t),light(t),diffuse(t),.822+.107*t/9.5,1.]
