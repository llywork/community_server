//#include <drogon/drogon.h>
//#include <iostream>
//#include <memory>
//#include <fstream>
//
//using namespace drogon;
//
//int main(){
//    //设置日志级别
//    trantor::Logger::setLogLevel(trantor::Logger::kInfo);
//
//    std::cout << "===== web server starting =====" << std::endl;
//    std::cout << "Loading configuration..." << std::endl;
//
//    try{
//        //加载配置文件
//        std::string configFile = "config/config.json";
//        //检查配置文件是否存在
//        std::ifstream file(configFile);
//        if(!file.good()){
//            std::cerr << "Error : Configuration file not found:" << configFile << std::endl;
//            return 1;
//        }
//        file.close();
//        //加载配置并启动服务器
//        app().loadConfigFile(configFile);
//        std::cout << "Configuration loaded successfully" << std::endl;
//        std::cout << "starting HTTP server..." << std::endl;
//        //设置服务器启动后的回调
//        app().setLogPath("./logs")
//            .setLogLevel(trantor::Logger::kInfo)
//            .addListener("0.0.0.0",8080)
//            .setThreadNum(0);
//
//        //注册服务器启动完成回调
//        app().registerBeginningAdvice([](){
//            std::cout << "=== Server started successfully ===" << std::endl;
//            std::cout << "Server is running on http://0.0.0.0:8080" << std::endl;
//            std::cout << "Press Ctrl + C to stop the server" << std::endl;
//        });
//        //注册数据库连接测试
//        app().registerBeginningAdvice([](){
//            try{
//                auto dbClient = app().getDbClient();
//                if(dbClient){
//                    std::cout << "Database connection established succussfully" << std::endl;
//                }else{
//                    std::cout << "Warning: No database client configured" << std::endl;
//                }
//            }catch(const std::exception& e){
//                std::cout << "Database connection error: " << e.what() << std::endl; 
//            }
//        });
//        //启动服务器（阻塞调用）
//        std::cout << "Initializing server..." << std::endl;
//        app().run();
//
//    }catch(const std::exception& e){
//        std::cerr << "Server startup failed" << e.what() <<std::endl;
//        return 1;
//    }catch(...){
//        std::cerr << "Unknown error occurred during server startup" << std::endl;
//        return 1;
//    }
//    std::cout << "Server shutdown complete" << std::endl;
//
//    
//
//    return 0;
//}


#include <drogon/drogon.h>
#include <iostream>

using namespace drogon;

int main(){
    // 设置日志级别
    trantor::Logger::setLogLevel(trantor::Logger::kInfo);

    std::cout << "===== web server starting =====" << std::endl;

    try{
        // 加载配置文件。如果文件不存在或格式错误，Drogon会抛出异常。
        app().loadConfigFile("config/config.json");
        std::cout << "Configuration loaded successfully." << std::endl;

        // 注册数据库连接测试
        app().registerBeginningAdvice([](){
            try{
                // 使用命名参数获取客户端，更安全
                auto dbClient = app().getDbClient("default"); 
                if(dbClient){
                    std::cout << "Database connection established successfully." << std::endl;
                }else{
                    // 理论上如果配置正确，不会走到这里
                    std::cerr << "Error: Database client is not available after configuration." << std::endl;
                }
            }catch(const std::exception& e){
                std::cerr << "Database connection error: " << e.what() << std::endl; 
            }
        });

        // 注册服务器启动完成回调
        app().registerBeginningAdvice([](){
            const auto& listeners = app().getListeners();
            if (!listeners.empty()) {
                std::cout << "=== Server started successfully ===" << std::endl;
                for (const auto& listener : listeners) {
                    std::cout << "Server is running on http://" << listener.toIpPort() << std::endl;
                }
                std::cout << "Press Ctrl + C to stop the server." << std::endl;
            }
        });

        // 启动服务器（阻塞调用）
        std::cout << "Initializing and running server..." << std::endl;
        app().run();

    }catch(const std::exception& e){
        std::cerr << "Server startup failed: " << e.what() <<std::endl;
        return 1;
    }
    
    std::cout << "Server shutdown complete." << std::endl;
    return 0;
}
