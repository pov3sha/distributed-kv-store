#include <iostream>
#include <grpcpp/grpcpp.h>
#include "kv.grpc.pb.h"
#include "storage.h"
#include "threadpool.h"

using grpc::Server;
using grpc::ServerBuilder;
using grpc::ServerContext;
using grpc::Status;
using kvstore::KVStore;
using kvstore::GetRequest;
using kvstore::GetResponse;
using kvstore::PutRequest;
using kvstore::PutResponse;

Storage storage;
ThreadPool pool(4);

class KVServiceImpl final : public KVStore::Service {
    Status Get(ServerContext* context, const GetRequest* request,
               GetResponse* response) override {
        std::string value;
        bool found = storage.get(request->key(), value);
        response->set_found(found);
        if(found) response->set_value(value);
        return Status::OK;
    }

    Status Put(ServerContext* context, const PutRequest* request,
               PutResponse* response) override {
        storage.put(request->key(), request->value());
        response->set_success(true);
        return Status::OK;
    }
};

void RunServer() {
    std::string server_address("0.0.0.0:50051");
    KVServiceImpl service;

    ServerBuilder builder;
    builder.AddListeningPort(server_address, grpc::InsecureServerCredentials());
    builder.RegisterService(&service);

    std::unique_ptr<Server> server(builder.BuildAndStart());
    std::cout << "Server listening on " << server_address << std::endl;
    server->Wait();
}

int main() {
    RunServer();
    return 0;
}
