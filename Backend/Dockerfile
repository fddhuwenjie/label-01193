FROM --platform=$BUILDPLATFORM alpine:3.19 AS builder

RUN apk add --no-cache g++ musl-dev cmake make

WORKDIR /app
COPY include/ include/
COPY src/ src/
COPY CMakeLists.txt .

RUN mkdir build && cd build && cmake .. && make

FROM alpine:3.19
WORKDIR /app
COPY --from=builder /app/build/equivalence .
CMD ["./equivalence"]
