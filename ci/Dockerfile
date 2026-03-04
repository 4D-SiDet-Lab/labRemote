FROM almalinux:9

# 1. Setup Environment
ENV APP_PATH=/root/labRemote
WORKDIR $APP_PATH
COPY . .

# 2. Configure Repositories & Install Dependencies
# Alma9 requires enabling the CRB (CodeReady Builder) repo for many -devel packages
RUN dnf -y install epel-release && \
    dnf config-manager --set-enabled crb && \
    dnf -y update && \
    dnf -y install \
        make \
        gcc \
        gcc-c++ \
        cmake \
        autoconf \
        automake \
        git \
        swig \
        json-c-devel \
        python3-devel \
        libftdi-devel \
        libftdi-cpp-devel \
        opencv-devel \
        libusb1-devel && \
    dnf clean all

# 3. Build libmpsse
RUN git clone https://github.com/l29ah/libmpsse.git && \
    cd libmpsse/src && \
    git checkout -b v1.3.2 v1.3.2 && \
    autoreconf -i && \
    ./configure CFLAGS="-std=c99" --disable-python && \
    make && make install

# 4. Build labRemote
ARG USE_PYTHON=on
RUN mkdir build && cd build && \
    cmake -DUSE_PYTHON=$USE_PYTHON .. && \
    make

# 5. Finalize Paths
ENV PATH=$APP_PATH/build/bin:$PATH
ENV PYTHONPATH=$APP_PATH/build/lib:$PYTHONPATH
