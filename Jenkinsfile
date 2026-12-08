pipeline {
  agent {
    dockerfile {
      filename 'ci/jenkins/Dockerfile.agent'
      dir '.'
      additionalBuildArgs '--build-arg DEBIAN_FRONTEND=noninteractive'
      reuseNode true
    }
  }

  options {
    timestamps()
    disableConcurrentBuilds()
    buildDiscarder(logRotator(numToKeepStr: '20'))
  }

  stages {
    stage('Host Tests') {
      steps {
        sh 'cmake -S . -B build/host -G Ninja -DCMAKE_BUILD_TYPE=RelWithDebInfo -DROBOT_EDGE_BUILD_TESTS=ON'
        sh 'cmake --build build/host -j"$(nproc)"'
        sh 'ctest --test-dir build/host --output-on-failure'
      }
    }

    stage('Cross Build armhf') {
      steps {
        sh '''
          export CROSS_COMPILE=arm-linux-gnueabihf-
          ./scripts/build.sh armhf
          ./scripts/package.sh armhf
          file dist/stage-armhf/bin/robot_edge_agent
          readelf -h dist/stage-armhf/bin/robot_edge_agent | grep -E "Class|Machine"
        '''
      }
    }

    stage('Archive') {
      steps {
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
