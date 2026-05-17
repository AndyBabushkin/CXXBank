#include "core/storage/FilePersistence.h"
#include "core/domain/CheckingAccount.h"
#include "core/domain/SavingsAccount.h"
#include "core/domain/CreditAccount.h"
#include "core/patterns/AccountFactory.h"
#include <fstream>
#include <filesystem>
#include <nlohmann/json.hpp>

namespace storage
{

using Json = nlohmann::json;

static Json transactionToJson(const domain::Transaction& tx)
{
    Json j;
    j["id"] = tx.id.value();
    j["type"] = static_cast<int>(tx.type);
    j["amountKopecks"] = tx.amount.kopecks();
    j["timestamp"] = tx.timestamp.time_since_epoch().count();
    if (tx.sourceAccount.has_value())
        j["sourceAccount"] = tx.sourceAccount->value();
    if (tx.targetAccount.has_value())
        j["targetAccount"] = tx.targetAccount->value();
    return j;
}

static domain::Transaction jsonToTransaction(const Json& j)
{
    domain::Transaction tx;
    tx.id = value::TransactionId(j["id"].get<std::string>());
    tx.type = static_cast<value::OperationType>(j["type"].get<int>());
    tx.amount = value::Money(j["amountKopecks"].get<int64_t>());
    tx.timestamp = std::chrono::system_clock::time_point(
        std::chrono::system_clock::duration(j["timestamp"].get<int64_t>()));
    if (j.contains("sourceAccount") && !j["sourceAccount"].is_null())
        tx.sourceAccount = value::AccountId(j["sourceAccount"].get<std::string>());
    if (j.contains("targetAccount") && !j["targetAccount"].is_null())
        tx.targetAccount = value::AccountId(j["targetAccount"].get<std::string>());
    return tx;
}

static Json accountToJson(const domain::AccountBase& acc)
{
    Json j;
    j["id"] = acc.getId().value();
    j["ownerId"] = acc.getOwnerId().value();
    j["accountName"] = acc.getName();
    j["balanceKopecks"] = acc.getBalance().kopecks();
    j["accountType"] = static_cast<int>(acc.getAccountType());
    j["transactionCounter"] = acc.getHistory().size() > 0
        ? std::stoi(acc.getHistory().back().id.value().substr(3)) : 0;

    switch (acc.getAccountType())
    {
    case services::AccountType::Checking:
    {
        auto& chk = static_cast<const domain::CheckingAccount&>(acc);
        j["overdraftKopecks"] = chk.getOverdraftLimit().kopecks();
        break;
    }
    case services::AccountType::Savings:
    {
        auto& sav = static_cast<const domain::SavingsAccount&>(acc);
        j["interestRate"] = sav.getInterestRate();
        j["minBalanceKopecks"] = sav.getMinBalance().kopecks();
        break;
    }
    case services::AccountType::Credit:
    {
        auto& crd = static_cast<const domain::CreditAccount&>(acc);
        j["creditLimitKopecks"] = crd.getCreditLimit().kopecks();
        j["interestRate"] = crd.getInterestRate();
        break;
    }
    }

    Json history = Json::array();
    for (const auto& tx : acc.getHistory())
        history.push_back(transactionToJson(tx));
    j["history"] = history;

    return j;
}

static std::shared_ptr<domain::AccountBase> jsonToAccount(const Json& j)
{
    auto type = static_cast<services::AccountType>(j["accountType"].get<int>());
    value::AccountId id(j["id"].get<std::string>());
    value::ClientId ownerId(j["ownerId"].get<std::string>());
    std::string accountName = j["accountName"].get<std::string>();

    std::unique_ptr<domain::AccountBase> acc;

    switch (type)
    {
    case services::AccountType::Checking:
        acc = patterns::AccountFactory::create(type, std::move(id), std::move(ownerId),
               accountName, value::Money(j.value("overdraftKopecks", 0)));
        break;
    case services::AccountType::Savings:
        acc = patterns::AccountFactory::create(type, std::move(id), std::move(ownerId),
               accountName, value::Money(0), j.value("interestRate", 0.0),
               value::Money(j.value("minBalanceKopecks", 0)));
        break;
    case services::AccountType::Credit:
        acc = patterns::AccountFactory::create(type, std::move(id), std::move(ownerId),
               accountName, value::Money(j.value("creditLimitKopecks", 0)),
               j.value("interestRate", 0.0));
        break;
    }

    acc->setBalanceForLoad(value::Money(j["balanceKopecks"].get<int64_t>()));
    acc->setTransactionCounterForLoad(j.value("transactionCounter", 0));

    return std::shared_ptr<domain::AccountBase>(std::move(acc));
}

void FilePersistence::save(const Repository<value::ClientId, domain::Client>& clients,
                            const Repository<value::AccountId, domain::AccountBase>& accounts,
                            int clientCounter, int accountCounter)
{
    std::filesystem::create_directories(basePath_);

    Json root;
    root["clientCounter"] = clientCounter;
    root["accountCounter"] = accountCounter;

    Json clientsArr = Json::array();
    for (const auto& [id, client] : clients.entries())
    {
        Json c;
        c["id"] = id.value();
        c["name"] = client->getName();
        c["pinHash"] = client->getPinHash();
        Json accArr = Json::array();
        for (const auto& accId : client->getAccounts())
            accArr.push_back(accId.value());
        c["accounts"] = accArr;
        clientsArr.push_back(c);
    }
    root["clients"] = clientsArr;

    Json accountsArr = Json::array();
    for (const auto& [id, account] : accounts.entries())
        accountsArr.push_back(accountToJson(*account));
    root["accounts"] = accountsArr;

    auto filePath = basePath_ + "/bank_data.json";
    std::ofstream ofs(filePath);
    ofs << root.dump(2);
    ofs.close();
}

void FilePersistence::load(Repository<value::ClientId, domain::Client>& clients,
                            Repository<value::AccountId, domain::AccountBase>& accounts,
                            int& clientCounter, int& accountCounter)
{
    auto filePath = basePath_ + "/bank_data.json";
    if (!std::filesystem::exists(filePath))
        return;

    std::ifstream ifs(filePath);
    if (!ifs.is_open())
        return;

    Json root;
    ifs >> root;
    ifs.close();

    clients.clear();
    accounts.clear();

    clientCounter = root.value("clientCounter", 0);
    accountCounter = root.value("accountCounter", 0);

    for (const auto& c : root["clients"])
    {
        auto id = value::ClientId(c["id"].get<std::string>());
        std::vector<value::AccountId> accIds;
        for (const auto& accId : c["accounts"])
            accIds.emplace_back(accId.get<std::string>());
        auto client = std::make_shared<domain::Client>(
            value::ClientId(c["id"].get<std::string>()),
            c["name"].get<std::string>(),
            c["pinHash"].get<std::string>(),
            std::move(accIds));
        clients.add(id, std::move(client));
    }

    for (const auto& a : root["accounts"])
    {
        auto id = value::AccountId(a["id"].get<std::string>());
        auto acc = jsonToAccount(a);
        accounts.add(id, acc);
    }
}

} // namespace storage
