pipeline {
  agent {
    dockerfile {
      filename 'ci/jenkins/Dockerfile.agent'
      dir '.'
      additionalBuildArgs '--build-arg DEBIAN_FRONTEND=noninteractive'
      args '-v /home/yx/tools:/opt/host-tools:ro'
      reuseNode true
    }
  }

  options {
    timestamps()
    disableConcurrentBuilds()
    buildDiscarder(logRotator(numToKeepStr: '20'))
  }

  parameters {
    booleanParam(
      name: 'BUILD_PACKAGE',
      defaultValue: false,
      description: 'Cross-build and archive armhf tarball (Bootlin toolchain on host)'
    )
  }

  environment {
    // Prefer Bootlin on the mounted host tools path; fall back to distro cross gcc.
    BOOTLIN_BIN = '/opt/host-tools/armv7-eabihf--glibc--stable-2020.08-1/bin'
  }

  stages {
    stage('Checkout Meta') {
      steps {
        echo "Branch=${env.BRANCH_NAME ?: 'n/a'} Change=${env.CHANGE_ID ?: 'n/a'} BUILD_PACKAGE=${params.BUILD_PACKAGE}"
      }
    }

    stage('Code Checks') {
      steps {
        sh 'chmod +x scripts/*.sh packaging/*.sh'
        sh './scripts/check.sh'
      }
    }

    stage('Host Build & Test') {
      steps {
        sh './scripts/build.sh host'
      }
    }

    stage('Package armhf') {
      when {
        expression { return params.BUILD_PACKAGE == true }
      }
      steps {
        sh '''
          set -euo pipefail
          if [ -x "${BOOTLIN_BIN}/arm-linux-g++" ]; then
            export PATH="${BOOTLIN_BIN}:$PATH"
            export CROSS_COMPILE=arm-linux-
          else
            echo "Bootlin toolchain not found at ${BOOTLIN_BIN}; falling back to arm-linux-gnueabihf-" >&2
            export CROSS_COMPILE=arm-linux-gnueabihf-
          fi
          ./scripts/build.sh armhf
          ./scripts/package.sh armhf
          file dist/stage-armhf/bin/robot_edge_agent
        '''
        archiveArtifacts artifacts: 'dist/robot_edge_agent-*-armhf.tar.gz', fingerprint: true
      }
    }
  }

  post {
    always {
      cleanWs(deleteDirs: false, notFailBuild: true)
    }
  }
}
