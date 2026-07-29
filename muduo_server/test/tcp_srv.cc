#include "../server.hpp"

uint64_t conn_id = 0;

std::unordered_map<uint64_t, PtrConnection> _conns;
void ConnectionDestory(const PtrConnection &conn) {
    _conns.erase(conn->Id());
}
void OnConnected(const PtrConnection &conn) {
    DBG_LOG("NEW CONNECTION:%p", conn.get());
}
void OnMessage(const PtrConnection &conn, Buffer *buf) {
    DBG_LOG("%s", buf->ReadPosition());
    buf->MoveReadOffset(buf->ReadAbleSize());
    std::string str = "Hello World";
    conn->Send(str.c_str(), str.size());
}
void Acceptor(EventLoop *loop, Channel *lst_channel) {
    int fd = lst_channel->Fd();
    int newfd = accept(fd, NULL, NULL);
    if (newfd < 0) { return; }
    conn_id++;
    PtrConnection conn(new Connection(loop, conn_id, newfd));  
    //连接内部传的参数，不需要我们去传
    conn->SetMessageCallback(std::bind(OnMessage, std::placeholders::_1, std::placeholders::_2));  
    conn->SetSrvClosedCallback(std::bind(ConnectionDestory, std::placeholders::_1)); 
    conn->SetConnectedCallback(std::bind(OnConnected, std::placeholders::_1)); 
    conn->EnableInactiveRelease(10);  //启动非活跃超时销毁
    conn->Established();  //就绪初始化
    _conns.insert(std::make_pair(conn_id, conn));
}

int main() {
    srand(time(NULL));
    EventLoop loop;
    Socket lst_sock;
    lst_sock.CreateServer(8080, "0.0.0.0", 1);
    //为监听套接字，创建一个Channel进行事件的管理，以及事件的处理
    Channel channel(&loop, lst_sock.Fd());
    //回调中，获取新连接，为新连接创建Channel并且添加监控
    channel.SetReadCallback(std::bind(Acceptor, &loop, &channel));
    channel.EnableRead();//启动可读事件监控
    while (1) {
        loop.Start();
    }
    lst_sock.Close();
    return 0;
}