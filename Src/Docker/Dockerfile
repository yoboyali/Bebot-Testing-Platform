FROM ubuntu:24.04

# 1. Install build tools and dependencies
RUN apt-get update && apt-get install -y \
      build-essential \
      cmake \
      git \
      libprotobuf-dev \
      protobuf-compiler \
      libomp-dev \
      libopencv-dev \
      && rm -rf /var/lib/apt/lists/*


# 2. Build and install ncnn globally
RUN git clone --depth=1 https://github.com/Tencent/ncnn.git /tmp/ncnn && \
    cmake -S /tmp/ncnn -B /tmp/ncnn/build \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_INSTALL_PREFIX=/usr/local \
        -DNCNN_VULKAN=OFF \
        -DNCNN_BUILD_EXAMPLES=OFF \
        -DNCNN_BUILD_TOOLS=OFF \
        -DNCNN_BUILD_BENCHMARK=OFF && \
    cmake --build /tmp/ncnn/build -j$(nproc) && \
    cmake --install /tmp/ncnn/build && \
    rm -rf /tmp/ncnn

# 3. Clone the main project
RUN git clone https://github.com/yoboyali/Bebot-Companion-robot.git /app

# 4. Obtain ollama-hpp
RUN git clone --depth=1 https://github.com/jmont-dev/ollama-hpp.git /tmp/ollama-hpp && \
    mkdir -p /app/ollama-hpp && \
    cp /tmp/ollama-hpp/singleheader/ollama.hpp /app/ollama-hpp/ollama.hpp && \
    rm -rf /tmp/ollama-hpp

WORKDIR /app

RUN cmake -B build -S .
RUN cmake --build build -j$(nproc)

CMD ["./build/Bebot_Companion_robot"]
