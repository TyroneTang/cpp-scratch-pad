FROM ubuntu:26.04 AS base

ENV DEBIAN_FRONTEND=noninteractive
ENV LANG=C.UTF-8
ENV LC_ALL=C.UTF-8
ENV HOME=/workspace

SHELL ["/bin/bash", "-c"]

# Keep apt cache enabled for BuildKit cache mounts
RUN rm -f /etc/apt/apt.conf.d/docker-clean

# ---------- Dev Utils & Build Tools --------------- #
RUN --mount=type=cache,id=cpp_base_lists,target=/var/lib/apt/lists,sharing=locked \
    --mount=type=cache,id=cpp_base_cache,target=/var/cache/apt,sharing=locked \
    apt-get update && \
    apt-get install -y --no-install-recommends \
    ca-certificates \
    git \
    bash-completion \
    iproute2 \
    wget \
    nano \
    iputils-ping \
    openssh-client \
    curl \
    rsync \
    vim \
    build-essential \
    locales \
    gnupg \
    unzip \
    zip \
    pkg-config \
    sudo \
    cmake \
    ninja-build

# ---------- LLVM / Clang Toolchain --------------- #
# Ubuntu 26.04 (resolute) ships Clang 21 by default in the official repos
RUN --mount=type=cache,id=cpp_base_lists,target=/var/lib/apt/lists,sharing=locked \
    --mount=type=cache,id=cpp_base_cache,target=/var/cache/apt,sharing=locked \
    apt-get update && \
    apt-get install -y --no-install-recommends \
    clang \
    clangd \
    lldb \
    lld \
    clang-tidy \
    clang-format \
    clang-tools \
    libc++-dev \
    libc++abi-dev \
    libclang-rt-21-dev \
    llvm

# Ensure unversioned clang-scan-deps is on PATH for C++20/23 modules with CMake
RUN if ! command -v clang-scan-deps >/dev/null 2>&1; then \
        ln -sf "$(compgen -G '/usr/bin/clang-scan-deps-*' | head -n 1)" /usr/bin/clang-scan-deps; \
    fi

# ---------- Workspace / Non-root User --------------- #
# Rename pre-existing ubuntu user (UID 1000) to devuser, with /workspace as home
RUN usermod -l devuser ubuntu && \
    groupmod -n devuser ubuntu && \
    usermod -d /workspace devuser && \
    usermod -s /bin/bash devuser && \
    rm -rf /home/ubuntu

# Create workspace dirs and give ownership
RUN mkdir -p /workspace/project /workspace/.cache /workspace/.local /workspace/.config && \
    chown -R devuser:devuser /workspace

RUN echo "devuser ALL=(ALL) NOPASSWD:ALL" >> /etc/sudoers

USER devuser
WORKDIR /workspace/project
