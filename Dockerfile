FROM ghcr.io/void-linux/void-glibc:latest

RUN xbps-install -Syu xbps && \
    xbps-install -Sy cmake gcc make git

WORKDIR /app

COPY . .

RUN cmake -S . -B build && cmake --build build


CMD ["./build/SIW_app"]
