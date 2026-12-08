# imx6ull-robot-edge

中等规模 C++ 机器人边缘代理示例：模拟 IMU/里程计 → 滤波 → 控制输出 → HTTP 健康检查。  
配套 **本机 Jenkins CI**：host 单测 + **armhf 交叉编译产物**，供 IMX6ULL（Debian armhf）手动 `scp` 验证。

## 快速开始（本机）

```bash
# 依赖：cmake, g++, ninja-build（可选）, 交叉链 g++-arm-linux-gnueabihf
./scripts/build.sh host          # 本机构建 + 单测
./scripts/build.sh armhf         # 交叉编译
./scripts/package.sh armhf       # 产出 dist/robot_edge_agent-*-armhf.tar.gz
```

本机试跑：

```bash
./build/host/robot_edge_agent --config configs/agent.yaml
# 另一终端
curl -s http://127.0.0.1:8088/health
```

## 上板验证（IMX6ULL）

```bash
BOARD=root@192.168.1.100   # 改成你的地址
scp dist/robot_edge_agent-*-armhf.tar.gz "$BOARD":/tmp/
ssh "$BOARD" 'mkdir -p /opt/robot-edge && tar -C /opt/robot-edge -xzf /tmp/robot_edge_agent-*-armhf.tar.gz'
ssh "$BOARD" '/opt/robot-edge/bin/run.sh'   # 前台运行；Ctrl+C 结束
# 另开 SSH：
ssh "$BOARD" 'curl -s http://127.0.0.1:8088/health'
```

验收：`health` 返回 JSON，`state` 为 `running`，`tick` 递增。

## GitHub + Jenkins 学习流

```text
feature 分支 → 开 PR → Jenkins Multibranch 跑 CI（轮询）
  → host tests 绿
  → 产出 armhf tar.gz（Artifacts）
→ 合并 main → 再下一份正式包
→ 本机下载产物 → scp 上板验证
```

Jenkins 启动与 Multibranch 配置见 [ci/jenkins/bootstrap.md](ci/jenkins/bootstrap.md)。

```bash
cd ci/jenkins && docker compose up -d --build
```

PR 默认流水线：**代码检查**（`scripts/check.sh`）+ **host 编译/单测**。  
armhf 打包为参数 **`BUILD_PACKAGE`**（默认关闭）；需要产物时再勾选。

> GitHub 云端打不到本机 `localhost:8080`，MVP 用 **Poll SCM**。要秒级触发再上 cloudflared/ngrok Webhook。

## 仓库结构

| 路径 | 作用 |
|------|------|
| `src/`, `include/` | 核心 / 感知 / 控制 / 健康检查 |
| `tests/` | GoogleTest |
| `cmake/toolchain-armhf.cmake` | armhf 交叉工具链文件 |
| `scripts/build.sh` / `package.sh` | 统一构建与打包 |
| `Jenkinsfile` | CI：host 测 + armhf 包 + archive |
| `ci/jenkins/` | Docker Compose 与构建镜像 |

## 交叉编译说明

IMX6ULL（Debian 11 / 较老 glibc）**不要用** Ubuntu 24.04 自带的 `g++-arm-linux-gnueabihf`（会要 `GLIBC_2.38`）。  
用 Bootlin 2020.08（glibc 2.31 系）：

```bash
export PATH="$HOME/tools/armv7-eabihf--glibc--stable-2020.08-1/bin:$PATH"
export CROSS_COMPILE=arm-linux-
./scripts/build.sh armhf && ./scripts/package.sh armhf
```

## 车载/机器人扩展方向

- CI 增加 clang-tidy / ASan（host）
- 专用 agent 自动 scp + 板端冒烟（真 CD）
- 双副本回滚、打 `.deb`、制品库
- CAN/ROS2 mock 接口层（CI 仍可纯软件跑）
