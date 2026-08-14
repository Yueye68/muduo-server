#include "http.hpp"
#include <sstream>

#define WWWROOT "./wwwroot/"
//打印完整请求报文工具函数
std::string RequestStr(const HttpRequest &req) {
	std::stringstream ss;
	ss << req._method << " " << req._path << " " << req._version << "\r\n";
	for (auto &it : req._params) {
		ss << it.first << ": " << it.second << "\r\n";
	}
	for (auto &it : req._headers) {
		ss << it.first << ": " << it.second << "\r\n";
	}
	ss << "\r\n";
	ss << req._body;
	return ss.str();
}
// /hello GET路由
void Hello(const HttpRequest &req, HttpResponse *rsp) {
	rsp->SetContent(RequestStr(req), "text/plain");
}
// /login POST登录路由
void Login(const HttpRequest &req, HttpResponse *rsp) {
    rsp->SetContent(RequestStr(req), "text/plain");
}
// PUT示例路由
void PutFile(const HttpRequest &req, HttpResponse *rsp) {
	std::string pathname = WWWROOT += req._path;
	Util::WriteFile(pathname, req._body);
}
// DELETE示例路由
void DelFile(const HttpRequest &req, HttpResponse *rsp) {
	rsp->SetContent(RequestStr(req), "text/plain");
}
int main() {
	HttpServer server(8080);
	server.SetThreadCount(3);
	//静态资源目录
	server.SetBasedir(WWWROOT);

	//注册各个路由
	server.Get("/hello", Hello);
	server.Post("/login", Login);
	server.Put("/1234.txt", PutFile);
	server.Delete("/1234.txt", DelFile);

	server.Listen();
	return 0;
}

