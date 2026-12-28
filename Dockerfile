FROM ubuntu:24.04

RUN apt-get update && apt-get install -y --no-install-recommends \
    g++ \
    cmake \
    make \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY server ./server
COPY data ./data

RUN cmake -S server -B server/build && cmake --build server/build -j

EXPOSE 8080
CMD ["./server/build/app"]
