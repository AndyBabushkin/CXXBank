#pragma once

#include <string>
#include <nlohmann/json.hpp>

namespace network
{

class Protocol
{
public:
    using Json = nlohmann::json;

    struct Request
    {
        std::string op;
        Json params;
    };

    struct Response
    {
        bool ok;
        Json data;
    };

    static Request parseRequest(const std::string& line);
    static Response parseResponse(const std::string& line);
    static std::string serializeRequest(const Request& req);
    static std::string serializeResponse(const Response& resp);
};

} // namespace network
