#pragma once

#include <string>
#include "core/storage/IPersistence.h"

namespace storage
{

class FilePersistence final : public IPersistence
{
public:
    explicit FilePersistence(std::string basePath) : basePath_(std::move(basePath)) {}

    void save(const Repository<value::ClientId, domain::Client>& clients,
              const Repository<value::AccountId, domain::AccountBase>& accounts,
              int clientCounter, int accountCounter) override;
    void load(Repository<value::ClientId, domain::Client>& clients,
              Repository<value::AccountId, domain::AccountBase>& accounts,
              int& clientCounter, int& accountCounter) override;

private:
    std::string basePath_;
};

} // namespace storage
