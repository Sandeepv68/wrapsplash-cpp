FROM ubuntu:24.04 AS base

ENV DEBIAN_FRONTEND=noninteractive

RUN apt-get update && apt-get install -y --no-install-recommends \
    ca-certificates \
    cmake \
    make \
    g++ \
    pkg-config \
    libcurl4-openssl-dev \
    nlohmann-json3-dev \
    libssl-dev \
    libgtest-dev \
    git \
    && rm -rf /var/lib/apt/lists/*

FROM base AS build

WORKDIR /app

COPY CMakeLists.txt ./
COPY cmake/ cmake/
COPY include/ include/
COPY src/ src/
COPY tests/ tests/

RUN cmake -B build -DWRAPSLASH_BUILD_TESTS=ON -DWRAPSLASH_BUILD_EXAMPLES=ON \
    && cmake --build build -j$(nproc)

FROM base AS test

WORKDIR /app

COPY --from=build /app/build build/

CMD ["ctest", "--test-dir", "build", "--output-on-failure"]
