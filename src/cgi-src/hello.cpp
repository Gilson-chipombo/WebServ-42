#include <iostream>

int main() {
	std::string body = "<html><head><title>CGI in C++</title></head>\n\
	<body><h1>Hello from C++ CGI</h1></body></html>\n";

	std::cout << "HTTP/1.1 200 OK\r\n";
    std::cout << "Content-Type: text/html\r\n";
	std::cout << "Content-Length: " << body.length() << "\r\n";
    std::cout << "Connection: keep-alive" << "\r\n";
	std::cout << "Host: webserver.com\r\n";
	std::cout << "\r\n";
    std::cout << body;

    return 0;
}
