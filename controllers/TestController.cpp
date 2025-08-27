#include "controllers/TestController.h"
#include <json/json.h>

void TestController::test(const HttpRequestPtr& req,std::function<void(const HttpResponsePtr&)>&& callback )
{
    Json::Value response;
    response["message"] = "Hello from DroGon Web Server";
    response["status"] = "success";
    response["timestamp"] = std::time(nullptr);

    auto resp = HttpResponse::newHttpJsonResponse(response);
    resp->setStatusCode(k200OK);
    callback(resp);
}

void TestController::health(const HttpRequestPtr& req, std::function<void(const HttpResponsePtr&)>&& callback)
{
    Json::Value response;
    response["status"] = "healthy";
    response["service"] = "Drogon Web Service";
    response["version"] = "1.0.0";
    response["database"] = "connected";

    auto resp = HttpResponse::newHttpJsonResponse(response);
    resp->setStatusCode(k200OK);
    callback(resp);
}