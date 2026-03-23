#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
#include <memory>
#include <atomic>

#include "kvServerRPC.pb.h"
#include "mprpcchannel.h"
#include "mprpccontroller.h"

// 模拟 Client 的测试脚本
// 需要确保 KvServer 已经启动并运行在指定端口
// 这里假设有3个节点，分别运行在 5000, 5001, 5002 端口 (Raft内部通信)
// RPC服务端口通常是 Raft端口 + 偏移量 或者 配置文件指定
// 根据 raftCore/kvServer.cpp 的构造函数，它启动了一个 RpcProvider
// 我们需要知道 KvServer 监听的 IP 和 Port

void TestPut(const std::string& ip, int port, const std::string& key, const std::string& value) {
    raftKVRpcProctoc::kvServerRpc_Stub stub(new MprpcChannel(ip, port, false));
    raftKVRpcProctoc::PutAppendArgs args;
    args.set_clientid("client_test");
    args.set_requestid(std::rand());
    args.set_op("Put");
    args.set_key(key);
    args.set_value(value);

    raftKVRpcProctoc::PutAppendReply reply;
    MprpcController controller;

    stub.PutAppend(&controller, &args, &reply, nullptr);

    if (controller.Failed()) {
        std::cout << "Put Failed: " << controller.ErrorText() << std::endl;
    } else {
        if (reply.err() == "OK") {
             std::cout << "Put OK: Key=" << key << ", Value=" << value << std::endl;
        } else {
             std::cout << "Put Error: " << reply.err() << std::endl;
        }
    }
}

void TestGet(const std::string& ip, int port, const std::string& key) {
    raftKVRpcProctoc::kvServerRpc_Stub stub(new MprpcChannel(ip, port, false));
    raftKVRpcProctoc::GetArgs args;
    args.set_clientid("client_test");
    args.set_requestid(std::rand());
    args.set_key(key);

    raftKVRpcProctoc::GetReply reply;
    MprpcController controller;

    stub.Get(&controller, &args, &reply, nullptr);

    if (controller.Failed()) {
        std::cout << "Get Failed: " << controller.ErrorText() << std::endl;
    } else {
        if (reply.err() == "OK") {
             std::cout << "Get OK: Key=" << key << ", Value=" << reply.value() << std::endl;
        } else {
             std::cout << "Get Error: " << reply.err() << std::endl;
        }
    }
}

int main(int argc, char** argv) {
    // 简单的测试逻辑
    // 假设 Node0 是 Leader，监听在 127.0.0.1:6000 (示例端口，需根据配置调整)
    std::string ip = "127.0.0.1";
    int port = 6000; // 假设

    if (argc > 2) {
        ip = argv[1];
        port = atoi(argv[2]);
    }

    std::cout << "Connecting to KvServer at " << ip << ":" << port << std::endl;

    TestPut(ip, port, "name", "Trae");
    std::this_thread::sleep_for(std::chrono::seconds(1));
    TestGet(ip, port, "name");
    
    TestPut(ip, port, "course", "Raft");
    std::this_thread::sleep_for(std::chrono::seconds(1));
    TestGet(ip, port, "course");

    return 0;
}
