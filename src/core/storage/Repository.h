#pragma once

#include <unordered_map>
#include <vector>
#include <memory>
#include <optional>

namespace storage
{

template<typename Id, typename Entity>
class Repository
{
public:
    void add(Id id, std::shared_ptr<Entity> entity)
    {
        store_[std::move(id)] = std::move(entity);
    }

    std::shared_ptr<Entity> find(const Id& id) const
    {
        auto it = store_.find(id);
        return it != store_.end() ? it->second : nullptr;
    }

    std::vector<std::shared_ptr<Entity>> findAll() const
    {
        std::vector<std::shared_ptr<Entity>> result;
        result.reserve(store_.size());
        for (const auto& [_, entity] : store_)
            result.push_back(entity);
        return result;
    }

    std::vector<std::pair<Id, std::shared_ptr<Entity>>> entries() const
    {
        std::vector<std::pair<Id, std::shared_ptr<Entity>>> result;
        result.reserve(store_.size());
        for (const auto& [id, entity] : store_)
            result.emplace_back(id, entity);
        return result;
    }

    void clear() { store_.clear(); }

    bool remove(const Id& id)
    {
        return store_.erase(id) > 0;
    }

    size_t size() const { return store_.size(); }

private:
    std::unordered_map<Id, std::shared_ptr<Entity>> store_;
};

} // namespace storage
