FROM alpine:3.22 AS build
RUN apk add --no-cache build-base cmake ninja pkgconf linux-headers iproute2 libnl3-dev
WORKDIR /src
COPY app/ ./app/
COPY CMakeLists.txt ./
RUN cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release && cmake --build build

FROM alpine:3.22
RUN apk add --no-cache iproute2 iproute2-tc iptables tcpdump iperf3 iputils libnl3
WORKDIR /app
COPY --from=build /src/build/tc-lab /usr/local/bin/tc-lab
COPY scripts/start-upf.sh /app/start-upf.sh
RUN chmod +x /app/start-upf.sh

ENTRYPOINT ["/bin/sh"]
