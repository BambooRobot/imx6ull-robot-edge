# Jenkins bootstrap (local learning)

## 1. Start Jenkins

```bash
cd ci/jenkins
docker compose up -d
docker compose logs -f jenkins
```

Open http://localhost:8080 and unlock with:

```bash
docker exec imx-robot-edge-jenkins cat /var/jenkins_home/secrets/initialAdminPassword
```

Install suggested plugins, create admin user.

## 2. Extra plugins

Manage Jenkins → Plugins → install:

- Docker Pipeline
- Pipeline
- Git
- GitHub Branch Source (optional but useful)

Also ensure the Jenkins container can run sibling containers via docker.sock. Install Docker CLI in Jenkins if needed, or use a Docker-enabled Jenkins image. For the learning MVP, the `Jenkinsfile` uses `dockerfile` agent which requires Docker Pipeline + docker CLI on the controller.

Quick docker CLI install inside the running Jenkins container (ephemeral unless baked into a custom image):

```bash
docker exec -u root imx-robot-edge-jenkins bash -lc '
  apt-get update && apt-get install -y docker.io || true
'
```

Prefer baking docker CLI into a custom Jenkins image for repeatability.

## 3. Create Multibranch Pipeline

1. New Item → Multibranch Pipeline → name `imx6ull-robot-edge`
2. Branch Sources → Git (or GitHub)
   - Project Repository: your GitHub clone URL
   - Credentials: GitHub PAT with `repo` scope
3. Build Configuration → by Jenkinsfile (Script Path: `Jenkinsfile`)
4. Scan Multibranch Pipeline Triggers → periodically, e.g. `H/2 * * * *`
5. Save → Scan Repository

## 4. PR flow

1. Push a feature branch / open Pull Request
2. Wait for scan (or click Scan Multibranch Pipeline Now)
3. Job for `PR-#` or branch should run host tests + armhf package
4. Download `robot_edge_agent-*-armhf.tar.gz` from Build Artifacts
5. `scp` to IMX6ULL and run (see root README)

Webhook (optional later): expose Jenkins with cloudflared/ngrok and add GitHub webhook to `/github-webhook/`.
