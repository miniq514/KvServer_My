#include <iostream>
#include "user.pb.h"
#include "mprpcchannel.h"
#include "mprpccontroller.h"

int main() {
    // 显式指定连接到 127.0.0.1:8001
    // 注意：MprpcChannel 的构造函数参数是 (ip, port, connectNow)
    MprpcChannel channel("127.0.0.1", 8001, true); 
    
    my_kv::UserService_Stub stub(&channel);
    
    my_kv::LoginRequest request;
    request.set_name("zhang san");
    request.set_pwd("123456");
    
    my_kv::LoginResponse response;
    MprpcController controller;

    std::cout << "Calling Login RPC..." << std::endl;
    stub.Login(&controller, &request, &response, nullptr);

    if (controller.Failed()) {
        std::cout << "RPC Failed: " << controller.ErrorText() << std::endl;
    } else {
        std::cout << "RPC Success!" << std::endl;
        std::cout << "Response success: " << response.success() << std::endl;
    }

    return 0;
}
