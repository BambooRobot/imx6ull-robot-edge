# Jenkins bootstrap (local learning)

## Pipeline behavior

| Stage | PR 默认 | 说明 |
|-------|---------|------|
| Code Checks | 是 | `scripts/check.sh`：clang-format dry-run + cppcheck |
| Host Build & Test | 是 | `./scripts/build.sh host` |
| Package armhf | **否** | 勾选参数 `BUILD_PACKAGE=true` 才打 Bootlin 交叉包并归档 |

Bootlin 工具链通过挂载宿主机 `/home/yx/tools` → 容器 `/opt/host-tools` 使用。

## 1. Start Jenkins

```bash
cd /home/yx/桌面/imx6ull-robot-edge/ci/jenkins
# Hub 慢时可用镜像：
# docker pull docker.m.daocloud.io/jenkins/jenkins:lts-jdk17
# docker tag docker.m.daocloud.io/jenkins/jenkins:lts-jdk17 jenkins/jenkins:lts-jdk17
docker compose up -d
docker compose logs -f jenkins
```

Open http://localhost:8080 ，初始密码：

```bash
docker exec imx-robot-edge-jenkins cat /var/jenkins_home/secrets/initialAdminPassword
```

安装推荐插件，创建管理员。

## 2. Extra plugins + Docker CLI

Manage Jenkins → Plugins：

- Docker / Docker Pipeline
- Pipeline
- Git
- GitHub Branch Source（建议）

Controller 已挂 `docker.sock`，还需要 **docker CLI**（`Jenkinsfile` 的 `dockerfile` agent 依赖它）：

```bash
# 从镜像拷贝 CLI（Hub 慢可用 daoCloud）
docker pull docker.m.daocloud.io/library/docker:27-cli
docker tag docker.m.daocloud.io/library/docker:27-cli docker:27-cli
docker create --name dcli docker:27-cli
docker cp dcli:/usr/local/bin/docker /tmp/docker-cli
docker rm dcli
docker cp /tmp/docker-cli imx-robot-edge-jenkins:/usr/local/bin/docker
docker exec imx-robot-edge-jenkins docker version
```

## 3. Create Multibranch Pipeline

1. New Item → **Multibranch Pipeline** → `imx6ull-robot-edge`
2. Branch Sources → GitHub（或 Git）
   - Owner/Repo：`BambooRobot/imx6ull-robot-edge`
   - Credentials：GitHub PAT（`repo`）
3. Build Configuration → Jenkinsfile
4. Scan Triggers → `H/2 * * * *`（本机无公网 Webhook 时用轮询）
5. Save → Scan Repository Now

## 4. PR 流

1. 开 feature 分支 / Pull Request  
2. 等扫描或手动 Scan  
3. PR Job 默认：检查 + host 编译测试（**不打包**）  
4. 需要板端包时：在 Build with Parameters 勾选 **BUILD_PACKAGE**，或在 Replay 时带上该参数  
5. 从 Artifacts 下载 `robot_edge_agent-*-armhf.tar.gz` → scp 上板  

Webhook（可选）：cloudflared/ngrok 暴露 `/github-webhook/`。
