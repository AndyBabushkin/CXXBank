#include "core/network/Protocol.h"

namespace network
{

Protocol::Request Protocol::parseRequest(const std::string& line)
{
    auto j = Json::parse(line);
    Request req;
    req.op = j["op"].get<std::string>();
    j.erase("op");
    if (!j.empty())
        req.params = j;
    return req;
}

Protocol::Response Protocol::parseResponse(const std::string& line)
{
    auto j = Json::parse(line);
    Response resp;
    resp.ok = j["status"].get<std::string>() == "ok";
    resp.data = j;
    return resp;
}

std::string Protocol::serializeRequest(const Request& req)
{
    Json j;
    j["op"] = req.op;
    if (!req.params.is_null())
        j.update(req.params);
    return j.dump() + "\n";
}

std::string Protocol::serializeResponse(const Response& resp)
{
    return resp.data.dump() + "\n";
}

} // namespace network
