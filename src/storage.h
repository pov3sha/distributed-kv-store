syntax = "proto3";

package kvstore;

service KVStore {
  rpc Get(GetRequest) returns (GetResponse);
  rpc Put(PutRequest) returns (PutResponse);
}

message GetRequest {
#pragma once
#include <unordered_map>
#include <shared_mutex>
#include <string>

class Storage {
public:
    bool put(const std::string& key, const std::string& value);
    bool get(const std::string& key, std::string& value);

private:
    std::unordered_map<std::string, std::string> store;
    std::shared_mutex rwlock;
};
