FROM ubuntu:22.04

RUN apt update && apt install -y build-essential cmake libgrpc++-dev protobuf-compiler

WORKDIR /app
COPY . .

RUN protoc -I proto --grpc_out=. --plugin=protoc-gen-grpc=`which grpc_cpp_plugin` proto/kv.proto
RUN protoc -I proto --cpp_out=. proto/kv.proto

RUN g++ -std=c++17 src/*.cpp kv.pb.cc kv.grpc.pb.cc -lgrpc++ -lprotobuf -lpthread -o kvstore

CMD ["./kvstore"]

