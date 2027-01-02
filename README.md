# AIM 四舵轮 · ROS 2 Jazzy 实验课

从 [第一课](lesson01/lecture1.ipynb) 开始。先在两个终端传一个数字，再看通信图。首课不需要构建、图形桌面或 C++ 内核。海龟和首课 C++ 都可选做。

第 2 课先构建。第 3 课起每个新终端使用下面四行。C++ 自测选 AIM C++17 (g++)，bash 命令放在 Ubuntu 终端。



```bash
cd ~/ros2_learning/lab_ws
source /opt/ros/jazzy/setup.bash
export ROS_DOMAIN_ID=67
source install/setup.bash
```



若只能用 SSH 无图形界面，可在虚拟机桌面打开终端跑海龟，或跳过海龟选做题。已构建的 lab_ws 独立于作业，实验只使用 /lab 话题，不接硬件。

- [第一单元 · 按下前进键，谁把速度告诉小车？](lesson01/lecture1.ipynb) — 给一条速度找到发送者、接收者和数据类型。
- [第二单元 · 从 cpp 到 ros2 run](lesson02/lecture2.ipynb) — 能区分找不到包、找不到程序和代码没更新。
- [第三单元 · 拆开一个 C++ 节点](lesson03/lecture3.ipynb) — 把刚学过的所有权用到订阅器和定时器上。
- [第四单元 · 让一帧遥控数据走完整条链](lesson04/lecture4.ipynb) — 独立发送、观察并解释三个话题。
- [第五单元 · 有话题却收不到数据](lesson05/lecture5.ipynb) — 让通信故意失败一次，再用证据修复。
- [第六单元 · 参数、Launch 与通信选择](lesson06/lecture6.ipynb) — 不重编就改变自转速度，知道何时使用服务。
- [第七单元 · 五通道 Hub 与断流保护](lesson07/lecture7.ipynb) — 独立分辨坏帧、静默和进程退出。
- [第八单元 · 四舵轮作业源码走读与验收](lesson08/lecture8.ipynb) — 能审查 AI 写的两个节点，自己改一条控制规则并验证。

## 最终验收

关闭练习节点，在 lab_ws 运行下面的命令。



```bash
ROS_DOMAIN_ID=71 python3 check.py
```



能解释每个 PASS、独立修改死区并补测试、从源码指出订阅和发布位置、区分急停和零速度，再进入真实作业。

参考 [cw_robot_ws](https://github.com/unnc-aim/aim-2627-rookie-courses/tree/main/Computing/Control/cw_robot_ws) 与 ROS2.pptx。
