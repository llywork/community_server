#pragma once

#include <drogon/HttpController.h>

using namespace drogon;

class TestController:public drogon::HttpController<TestController>
{
public:
    METHOD_LIST_BEGIN
    ADD_METHOD_TO(TestController::test,"/api/test",Get);
    ADD_METHOD_TO(TestController::health,"/api/health",Get);
    METHOD_LIST_END

    //测试接口
    void test(const HttpRequestPtr& req,std::function<void(const HttpResponsePtr&)>&& callback);
    //健康检查接口
    void health(const HttpRequestPtr&req,std::function<void(const HttpResponsePtr&)>&& callback);


};