#include "storage.h"

bool Storage::put(const std::string& key, const std::string& value) {
    std::unique_lock lock(rwlock);
    store[key] = value;
    return true;
}

bool Storage::get(const std::string& key, std::string& value) {
    std::shared_lock lock(rwlock);
    if (store.find(key) == store.end()) return false;
    value = store[key];
    return true;
}

