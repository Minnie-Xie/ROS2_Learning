# AIM 四舵轮 · ROS 2 Jazzy 实验课

从 [第一课](lesson01/lecture1.ipynb) 开始。先在两个终端传一个数字，再看通信图。首课不需要构建、图形桌面或 C++ 内核。海龟和首课 C++ 都可选做。

第 2 课按工程生命周期新增一个离线 PID 测试节点。完成 02D 构建后，第 02E 与后续每个新终端使用下面四行。C++ 自测选 AIM C++17 (g++)，bash 命令放在 Ubuntu 终端。



```bash
cd ~/ros2_learning/lab_ws
source /opt/ros/jazzy/setup.bash
export ROS_DOMAIN_ID=67
source install/setup.bash
```



若只能用 SSH 无图形界面，可在虚拟机桌面打开终端跑海龟，或跳过海龟选做题。已构建的 lab_ws 独立于作业，实验只使用 /lab 话题，不接硬件。

- [第一单元 · 按下前进键，谁把速度告诉小车？](lesson01/lecture1.ipynb) — 给一条速度找到发送者、接收者和数据类型。
- [第二单元 · 从 cpp 到 ros2 run（总览）](lesson02/lecture2.ipynb) — 一个 PID 节点的五阶段工程生命周期。
  - [02A Source Code](lesson02A/lecture2A.ipynb) — 拆分纯 C++ PID 算法与 ROS 节点，独立测试。
  - [02B Package](lesson02B/lecture2B.ipynb) — 在已有 aim_lab 中组织源码，读懂 package.xml。
  - [02C Build Configuration](lesson02C/lecture2C.ipynb) — 通过 CMake 定义目标、依赖与安装。
  - [02D Build](lesson02D/lecture2D.ipynb) — 用 colcon 构建，识别编译与链接错误。
  - [02E Environment & Execution](lesson02E/lecture2E.ipynb) — 加载环境，启动 pid_test，观察真实 ROS 消息。
  - [原 C++ 语法讲义和练习（按需补学）](appendix_cpp/README.md) — 原 02A–02E 完整保留。
- [第三单元 · 拆开一个 C++ 节点](lesson03/lecture3.ipynb) — 把刚学过的所有权用到订阅器和定时器上。
- [第四单元 · 让一帧遥控数据走完整条链](lesson04/lecture4.ipynb) — 独立发送、观察并解释三个话题。
- [第五单元 · 有话题却收不到数据](lesson05/lecture5.ipynb) — 让通信故意失败一次，再用证据修复。
- [第六单元 · 参数、Launch 与通信选择](lesson06/lecture6.ipynb) — 不重编就改变自转速度，知道何时使用服务。
- [第七单元 · 五通道 Hub 与断流保护](lesson07/lecture7.ipynb) — 独立分辨坏帧、静默和进程退出。
- [第八单元 · 四舵轮作业源码走读与验收](lesson08/lecture8.ipynb) — 能审查 AI 写的两个节点，自己改一条控制规则并验证。

## 两条验收路线

**新增离线单环 PID 节点**：在包根目录运行不依赖 ROS 的 C++ 单元测试。

```bash
cd ~/ros2_learning/lab_ws/src/aim_lab
g++ -std=c++17 -Wall -Wextra -Wpedantic -Iinclude src/pid_test_controller.cpp test/pid_test_unit.cpp -o /tmp/pid_test_unit
/tmp/pid_test_unit
```

02D 构建成功后，按 02E 在两个终端分别启动 `ros2 run aim_lab pid_test`、观察 `ros2 topic echo /lab/pid/sample --once`；四字段为目标、旧模拟速度、控制量、新模拟速度。该节点不读写真实电机、不代表位控或双环已完成。

**原 Hub/Chassis 集成验收**（第 07–08 课）：

关闭练习节点，在 lab_ws 运行下面的命令。



```bash
ROS_DOMAIN_ID=71 python3 check.py
```



能解释每个 PASS、独立修改死区并补测试、从源码指出订阅和发布位置、区分急停和零速度，再进入真实作业。

参考 [cw_robot_ws](https://github.com/unnc-aim/aim-2627-rookie-courses/tree/main/Computing/Control/cw_robot_ws) 与 ROS2.pptx。

