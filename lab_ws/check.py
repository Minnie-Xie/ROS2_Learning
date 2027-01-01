import rclpy,time,subprocess
from geometry_msgs.msg import Twist
from std_msgs.msg import Float64MultiArray as Frame
rclpy.init()
n=rclpy.create_node('offline_check')
p=n.create_publisher(Frame,'/lab/rc',1)
seen=[]
s=n.create_subscription(Twist,'/lab/preview',lambda m:seen.append((m.linear.x,m.linear.y,m.angular.z)),1)
children=[]
def check(label,data,expected,seconds=0.7):
    seen.clear()
    end=time.monotonic()+seconds
    while time.monotonic()<end:
        if data is not None: p.publish(Frame(data=list(map(float,data))))
        rclpy.spin_once(n,timeout_sec=0.04)
    assert len(seen)>=2 and seen[-2:]==[expected]*2,(label,seen[-3:])
    print('PASS',label,seen[-1])
try:
    for exe in ['hub','chassis']:
        children.append(subprocess.Popen(['./install/aim_lab/lib/aim_lab/'+exe]))
    zero=(0.,0.,0.)
    normal=[.6,.02,.1,0,0,1,0,0]
    check('startup',None,zero,2.5)
    check('normal',normal,(.6,0.,.1))
    check('timeout',None,zero)
    for label,tail in [('stop',[-1,1,0,0]),('offline',[0,0,0,0]),('lost',[0,1,1,0]),('fail',[0,1,0,1])]:
        check('spin',normal[:4]+[1,1,0,0],(0.,0.,1.))
        check(label,normal[:4]+tail,zero)
    check('recover',normal,(.6,0.,.1))
    children[0].terminate();children[0].wait()
    check('hub_exit',None,zero)
finally:
    for proc in children:
        if proc.poll() is None: proc.terminate();proc.wait()
    n.destroy_node();rclpy.shutdown()