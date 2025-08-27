#pragma once

#include <drogon/HttpController.h>
#include <json/json.h>
#include "Users.h"

using namespace drogon;
using namespace drogon_model::community_db;

class UserController:public drogon::HttpController<UserController>
{
public:
    METHOD_LIST_BEGIN
    // GET /api/users - 获取所有用户
    ADD_METHOD_TO(UserController::getAllUsers,"/api/users",Get);
    // GET /api/users/{id} - 获取特定用户
    ADD_METHOD_TO(UserController::getUserById,"/api/users/{id}",Get);
    // POST /api/users - 创建新用户
    ADD_METHOD_TO(UserController::createUser,"/api/users",Post);
    // PUT /api/users/{id} - 更新用户信息
    ADD_METHOD_TO(UserController::updateUser,"/api/users/{id}",Put);
    // DELETE /api/users/{id} - 删除用户
    ADD_METHOD_TO(UserController::deleteUser,"/api/users/{id}",Delete);
    // GET /api/users/search?name={name} - 按名称搜索用户
    ADD_METHOD_TO(UserController::searchUsers,"/api/users/search",Get);
    METHOD_LIST_END

    void getAllUsers(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback);
    void getUserById(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback,
                    const std::string& userId);
    void createUser(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback);
    void updateUser(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback,
                    const std::string& userId);
    void deleteUser(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback,
                    const std::string& userId);
    void searchUsers(const HttpRequestPtr& req,
                    std::function<void(const HttpResponsePtr&)>&& callback);
private:
    //将用户对象转换为json
    Json::Value userToJson(const Users& user);
    //验证用户输入
    bool validateUserInput(const Json::Value& json, std::string& errorMsg);
    //创建错误响应
    HttpResponsePtr createErrorResponse(const std::string& message,
        HttpStatusCode code = k400BadRequest);
    //创建成功响应
    HttpResponsePtr createSuccessResponse(const Json::Value& data,
        HttpStatusCode code = k200OK);
    
};