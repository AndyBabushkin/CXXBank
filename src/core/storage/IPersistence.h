#pragma once

#include "core/storage/Repository.h"
#include "core/domain/Client.h"
#include "core/domain/AccountBase.h"

namespace storage
{

class IPersistence
{
public:
    virtual ~IPersistence() = default;
    virtual void save(const Repository<value::ClientId, domain::Client>& clients,
                      const Repository<value::AccountId, domain::AccountBase>& accounts) = 0;
    virtual void load(Repository<value::ClientId, domain::Client>& clients,
                      Repository<value::AccountId, domain::AccountBase>& accounts) = 0;
};

} // namespace storage
