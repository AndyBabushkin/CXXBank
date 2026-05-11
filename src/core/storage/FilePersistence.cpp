#include "core/storage/FilePersistence.h"
#include <fstream>
#include <filesystem>

namespace storage
{

void FilePersistence::save(const Repository<value::ClientId, domain::Client>& clients,
                            const Repository<value::AccountId, domain::AccountBase>& accounts)
{
    std::filesystem::create_directories(basePath_);
    auto clientFile = basePath_ + "/clients.dat";
    auto accFile = basePath_ + "/accounts.dat";
    std::ofstream ofs(clientFile);
    ofs << clients.size();
    ofs.close();
    std::ofstream ofs2(accFile);
    ofs2 << accounts.size();
    ofs2.close();
}

void FilePersistence::load(Repository<value::ClientId, domain::Client>&,
                            Repository<value::AccountId, domain::AccountBase>&)
{
}

} // namespace storage
