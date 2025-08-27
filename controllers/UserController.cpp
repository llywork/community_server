#include "controllers/UserController.h"
#include <drogon/HttpResponse.h>
//#include <drogon/orm/Mapper.h>

//using namespace drogon;
using namespace drogon::orm;
using namespace drogon_model::community_db;

void UserController::getAllUsers(const HttpRequestPtr& req,
                                std::function<void(const HttpResponsePtr&)>&& callback)
{
    LOG_DEBUG << "Getting all users";
    try{
        auto dbClient = app().getDbClient();
        auto mapper = Mapper<Users>(dbClient);

        //获取分页参数
        auto params = req->getParameters();
        int page = 1;
        int limit = 10;

        if(params.find("page") != params.end())
        {
            page = std::stoi(params["page"]);
        }
        if(params.find("limit") != params.end())
        {
            limit = std::stoi(params["limit"]);
            limit = std::min(limit, 100);
        }
        int offset = (page - 1) * limit;
        //查询用户
        auto users = mapper.orderBy(Users::Cols::_id)
                            .limit(limit)
                            .offset(offset)
                            .findAll();
        //获取总数
        auto totalCount = mapper.count();

        Json::Value result;
        result["users"] = Json::Value(Json::arrayValue);

        for(const auto& user : users)
        {
            result["users"].append(userToJson(user));
        }

        result["pagination"]["page"] = page;
        result["pagination"]["limit"] = limit;
        result["pagination"]["total"] = static_cast<int>(totalCount);
        result["pagination"]["pages"] = (totalCount + limit-1)/limit;
        callback(createSuccessResponse(result));
    }catch (const std::exception& e){
        LOG_ERROR << "Error getting users: " << e.what();
        callback(createErrorResponse("Failed to retrieve users",k500InternalServerError));
    }
}


void UserController::getUserById(const HttpRequestPtr& req,
                                std::function<void(const HttpResponsePtr&)>&& callback,
                                const std::string& userId)
{
    LOG_DEBUG << "Getting user by ID: " << userId;
    try
    {
        int id = std::stoi(userId);
        auto dbClient = app().getDbClient();
        auto mapper = Mapper<Users>(dbClient);

        auto user = mapper.findByPrimaryKey(id);
        
        Json::Value result;
        result["user"] = userToJson(user);
        callback(createSuccessResponse(result));
    }
    catch(const UnexpectedRows& e){
        callback(createErrorResponse("User not found",k404NotFound));
    }
    catch(const std::invalid_argument& e){
        callback(createErrorResponse("Invalid user ID format"));
    }
    catch(const std::exception& e)
    {
        LOG_ERROR << "Error getting user: " << e.what();
        callback(createErrorResponse("Failed to retrieve user", k500InternalServerError));
    }

}


void UserController::createUser(const HttpRequestPtr& req,
                                std::function<void(const HttpResponsePtr&)>&& callback)
{
    LOG_DEBUG << "Creating new user";

    try{
        auto json = req->getJsonObject();
        if(!json){
            callback(createErrorResponse("Invalid Json format"));
            return;
        }
        std::string errorMsg;
        if(!validateUserInput(*json,errorMsg)){
            callback(createErrorResponse(errorMsg));
            return;
        }

        auto dbClient = app().getDbClient();
        auto mapper = Mapper<Users>(dbClient);

        //创建新用户对象
        Users newUser;
        if(json->isMember("username")){
            newUser.setUsername((*json)["username"].asString());
        }
        if (json->isMember("password")) {
            newUser.setPassword((*json)["password"].asString());
        }

        //设置创建时间
        //newUser.setCreatedAt(trantor::Date::now());
        //newUser.setUpdatedAt(trantor::Date::now());
        //保存到数据库
        mapper.insert(newUser);

        Json::Value result;
        result["message"] = "User created successfully";
        result["user"] = userToJson(newUser);

        callback(createSuccessResponse(result,k201Created));
    }catch(const std::exception& e){
        LOG_ERROR << "Error creating user: " << e.what();
        if(std::string(e.what()).find("Duplicate entry") != std::string::npos)
        {
            callback(createErrorResponse("Username already exists"));
        }else
            callback(createErrorResponse("Failed to create user",k500InternalServerError));
    }
}

void UserController::updateUser(const HttpRequestPtr& req,
                                std::function<void(const HttpResponsePtr&)>&& callback,
                                const std::string& userId)
{
    LOG_DEBUG << "Updating user ID: " << userId;
    try{
        int id = std::stoi(userId);
        auto json = req->getJsonObject();
        if(!json){
            callback(createErrorResponse("Invalid Json format"));
            return;
        }

        auto dbClient = app().getDbClient();
        auto mapper = Mapper<Users>(dbClient);
        
        auto userToUpdate = mapper.findByPrimaryKey(id);
        if(json->isMember("name")){
            userToUpdate.setUsername((*json)["username"].asString());
        }
        if(json->isMember("password")){
            userToUpdate.setPassword((*json)["password"].asString());
        }
        mapper.update(userToUpdate);
        Json::Value result;
        result["message"] = "User updated successfully";
        result["user"] = userToJson(userToUpdate);
        callback(createSuccessResponse(result));

    }
    catch(const UnexpectedRows& e){
        callback(createErrorResponse("User not found",k404NotFound));
    }
    catch(const std::invalid_argument& e){
        callback(createErrorResponse("Invalid user ID format"));
    }catch(const std::exception& e){
        LOG_ERROR << "Error updating user: " << e.what();
        callback(createErrorResponse("Failed to update user",k500InternalServerError));
    }
}


void UserController::deleteUser(const HttpRequestPtr& req,
                                std::function<void(const HttpResponsePtr&)>&& callback,
                                const std::string& userId)
{
    LOG_DEBUG << "Deleting user ID: " << userId;
    try{
        int id = std::stoi(userId);
        auto dbClient = app().getDbClient();
        auto mapper = Mapper<Users>(dbClient);

        //auto user = mapper.findByPrimaryKey(id);
        //if(!user){
        //    callback(createErrorResponse("User not found ",k404NotFound));
        //    return;
        //}
        //删除用户

        size_t deleteRows = mapper.deleteByPrimaryKey(id);
        if(deleteRows > 0){
            Json::Value result;
            result["message"] = "User deleted successfully";
            callback(createSuccessResponse(result));
        }else{
            callback(createErrorResponse("User not found ",k404NotFound));
        }
    }catch (const std::invalid_argument& e){
        callback(createErrorResponse("Invalid user ID format"));
    }catch(const std::exception& e){
        LOG_ERROR << "Error deleting user: " << e.what();
        callback(createErrorResponse("Failed to delete user",k500InternalServerError));
    }
}

void UserController::searchUsers(const HttpRequestPtr& req,
                                std::function<void(const HttpResponsePtr&)>&& callback)
{
    LOG_DEBUG << "Searching users";
    try
    {
        auto params = req->getParameters();
        if(params.find("name") == params.end()){
            callback(createErrorResponse("Missing 'name' parameter"));
            return;
        }

        std::string searchName = params.at("name");
        auto dbClient = app().getDbClient();
        auto mapper = Mapper<Users>(dbClient);

        //模糊搜索用户名或全名
        auto users = mapper.findBy(
            Criteria(Users::Cols::_username,
            CompareOperator::Like,"%"+ searchName + "%")
        );

        Json::Value result;
        result["users"] = Json::Value(Json::arrayValue);

        for(const auto& user: users){
            result["users"].append(userToJson(user));
        }

        result["search_term"] = searchName;
        result["count"] = static_cast<int>(users.size());

        callback(createSuccessResponse(result));
    }
    catch(const std::exception& e)
    {
        LOG_ERROR << "Error searching users: " << e.what();
        callback(createErrorResponse("Failed to search users",k500InternalServerError));
    }

}


//辅助方法实现
Json::Value UserController::userToJson(const Users& user){
    Json::Value json;
    json["id"] = user.getValueOfId();
    json["username"] = user.getValueOfUsername();
    //json["password"] = user.getValueOfPassword();
    json["created_at"] = user.getValueOfCreatedAt().toDbStringLocal();
    json["updated_at"] = user.getValueOfUpdatedAt().toDbStringLocal();
    return json;
}


bool UserController::validateUserInput(const Json::Value& json, std::string& errorMsg){
    if(!json.isMember("username") || json["username"].asString().empty()){
        errorMsg = "Username is required";
        return false;
    }
    if(!json.isMember("password") || json["password"].asString().empty()){
        errorMsg = "Password is required";
        return false;
    }
    return true;
}

HttpResponsePtr UserController::createErrorResponse(const std::string& message, HttpStatusCode code){
    Json::Value json;
    json["error"] = true;
    json["message"] = message;
    //json["timestamp"] = std::time(nullptr);

    auto resp = HttpResponse::newHttpJsonResponse(json);

    resp->setStatusCode(code);
    return resp;
}


HttpResponsePtr UserController::createSuccessResponse(const Json::Value& data,HttpStatusCode code){
    Json::Value json;
    json["error"] = false;
    // json["timestamp"] = std::time(nullptr);

    for(const auto& key : data.getMemberNames()){
        json[key] = data[key];
    }

    auto resp = HttpResponse::newHttpJsonResponse(json);
    resp->setStatusCode(code);
    return resp;
}


