#include <iostream>
#include <string>
#include "user.pb.h"
#include "rpcprovider.h"

class UserService : public my_kv::UserService {
public:
    bool Login(std::string name, std::string pwd) {
        std::cout << "Doing local service: Login" << std::endl;
        std::cout << "name:" << name << " pwd:" << pwd << std::endl;
        return true;
    }

    // 重写基类方法
    void Login(::google::protobuf::RpcController* controller,
                       const ::my_kv::LoginRequest* request,
                       ::my_kv::LoginResponse* response,
                       ::google::protobuf::Closure* done) override {
        std::cout << "UserService::Login called via RPC!" << std::endl;
        std::string name = request->name();
        std::string pwd = request->pwd();

        bool ret = Login(name, pwd); // 做本地业务

        response->set_errcode(0);
        response->set_errmsg("");
        response->set_success(ret);

        done->Run();
    }
};

int main(int argc, char **argv) {
    // 启动Provider
    RpcProvider provider;
    provider.NotifyService(new UserService());
    
    // 启动服务，监听端口 8001
    std::cout << "Starting RpcProvider on port 8001..." << std::endl;
    provider.Run(1, 8001);
    
    return 0;
}
