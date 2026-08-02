all:client server
client:tcp_cli.cc
	g++ -std=c++17 $^ -o $@
server:server.cc
	g++ -g -std=c++17 $^ -o $@ -lpthread
.PHONY:clean
clean:
	rm -f client server
