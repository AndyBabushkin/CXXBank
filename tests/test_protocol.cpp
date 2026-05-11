#include <gtest/gtest.h>
#include "core/network/Protocol.h"

TEST(ProtocolTest, SerializeAndParseRequest)
{
    network::Protocol::Request req;
    req.op = "GET_BALANCE";
    nlohmann::json p;
    p["accountId"] = "ACC-1";
    req.params = std::move(p);
    auto str = network::Protocol::serializeRequest(req);
    auto parsed = network::Protocol::parseRequest(str);
    EXPECT_EQ(parsed.op, "GET_BALANCE");
    EXPECT_EQ(parsed.params["accountId"].get<std::string>(), "ACC-1");
}

TEST(ProtocolTest, SerializeAndParseResponse)
{
    nlohmann::json respJson;
    respJson["status"] = "ok";
    respJson["balanceKopecks"] = 150000;
    auto str = respJson.dump() + "\n";
    auto parsed = network::Protocol::parseResponse(str);
    EXPECT_TRUE(parsed.ok);
    EXPECT_EQ(parsed.data["balanceKopecks"].get<int64_t>(), 150000);
}

TEST(ProtocolTest, ParseErrorResponse)
{
    nlohmann::json errJson;
    errJson["status"] = "error";
    errJson["message"] = "Not found";
    auto str = errJson.dump() + "\n";
    auto parsed = network::Protocol::parseResponse(str);
    EXPECT_FALSE(parsed.ok);
}
