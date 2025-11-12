//sebastian--
// I AM A GENIUS WHO CAN WRITE NETWORKS!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!


#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>

#pragma comment(lib, "ws2_32.lib")


void server() {

	//startup
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0)
		printf("cout << ERROR: Failed to start WSA << std::endl;");
	return 0;

	//socket
	SOCKET ServerSocket;
	ServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (ServerSocket == INVALID_SOCKET) {
		printf("cout << ERROR: Failed to create ServerSocket << std::endl;");
		return 0;
	}

	//bind
	struct sockaddr_in SvrAddr;
	SvrAddr.sin_family = AF_INET;
	SvrAddr.sin_addr.s_addr = INADDR_ANY;
	SvrAddr.sin_port = htons(27000);
	if (bind(ServerSocket, (struct sockaddr*)&SvrAddr, sizeof(SvrAddr)) == SOCKET_ERROR)
	{
		close(ServerSocket);
		WSACleanup();
		printf("cout << ERROR: Failed to bind ServerSocket << std::endl;");
		return 0;
	}

	//listen
	if (listen(ServerSocket, 1) == SOCKET_ERROR) {
		close(ServerSocket);
		WSACleanup();
		printf("cout << ERROR: listen failed to configure ServerSocket << std::endl;");
		return 0;
	}

	//accept
	SOCKET ConnectionSocket;
	ConnectionSocket = SOCKET_ERROR;
	if ((ConnectionSocket = accept(ServerSocket, NULL, NULL)) == SOCKET_ERROR) {
		close(ServerSocket);
		WSACleanup();
		return 0;
	}

	char msg =  '0';
	//recieve
	while (msg != 'Q') {
		printf("\nrecieving:\n");
		recv(ConnectionSocket, &msg, sizeof(msg), 0);

		char snt = getchar();

		printf("\nsending:\n");
		send(ConnectionSocket, &snt, sizeof(snt), 0);

	}

	//send

	//closesocket
	close(ConnectionSocket);
	close(ServerSocket);
	//cleanup
	WSACleanup();


}