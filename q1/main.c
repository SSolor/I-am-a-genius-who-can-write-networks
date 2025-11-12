//sebastian--
// I AM A GENIUS WHO CAN WRITE NETWORKS!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!


#include <winsock2.h>
#include <ws2tcpip.h>
#include <stdio.h>
#pragma comment(lib, "ws2_32.lib")

#include "Cards.h"

int main(void) {

	//startup
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		printf("cout << ERROR: Failed to start WSA << std::endl;");
		return 0;
	}
	printf("succesfull startup\n");

	//socket
	SOCKET ServerSocket;
	ServerSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (ServerSocket == INVALID_SOCKET) {
		printf("cout << ERROR: Failed to create ServerSocket << std::endl;");
		return 0;
	}
	printf("succseful socket creation\n");

	//bind
	struct sockaddr_in SvrAddr;
	SvrAddr.sin_family = AF_INET;
	SvrAddr.sin_addr.s_addr = INADDR_ANY;
	SvrAddr.sin_port = htons(27000);
	if (bind(ServerSocket, (struct sockaddr*)&SvrAddr, sizeof(SvrAddr)) == SOCKET_ERROR)
	{
		closesocket(ServerSocket);
		WSACleanup();
		printf("cout << ERROR: Failed to bind ServerSocket << std::endl;");
		return 0;
	}
	printf("succesfull bind\n");

	//listen
	if (listen(ServerSocket, 1) == SOCKET_ERROR) {
		closesocket(ServerSocket);
		WSACleanup();
		printf("cout << ERROR: listen failed to configure ServerSocket << std::endl;");
		return 0;
	}
	printf("listening...\n");

	//accept
	SOCKET ConnectionSocket;
	ConnectionSocket = SOCKET_ERROR;
	if ((ConnectionSocket = accept(ServerSocket, NULL, NULL)) == SOCKET_ERROR) {
		closesocket(ServerSocket);
		WSACleanup();
		return 0;
	}
	printf("match found!\n");

	FULLDECK f = initDeck();
	CARD self = f.facedown;
	CARD opp = f.facedown;


	printf("a. play  q. quit\n");
	char in = GetUserInput("aq");
	//recieve
	while (in != 'q') {


		self = drawCard(&f);
		send(ConnectionSocket, &self, sizeof(self),0);
		opp = drawCard(&f);
		send(ConnectionSocket, &opp, sizeof(opp), 0);

		//printf("%d, %d, %d\n", self.sui, self.ran, self.address);
		//printf("%d, %d, %d\n", opp.sui, opp.ran, opp.address);

		printf("\033[%d;0H", 1);
		displayHand(&self, 1);
		printf("\033[%d;0H", 21);
		displayHand(&opp, 1);

		if (opp.ran > self.ran) {
			printf("\033[%d;0H", 19);
			printf("you lose!\n");
		}
		else if (opp.ran < self.ran) {
			printf("\033[%d;0H", 19);
			printf("you win!\n");
		}
		else {
			printf("\033[%d;0H", 19);
			printf("tie...\n");
		}
		
		printf("play again? a/q\n");
		in = GetUserInput("aq\n");
		char kill = '0';
		if (in == 'q')
			kill = '-';
		send(ConnectionSocket, &kill, sizeof(kill), 0);

		//recv(ConnectionSocket, &msg, sizeof(msg), 0);
		system("cls");

	}

	//send

	printf("finished\n");
	//closesocket
	closesocket(ConnectionSocket);
	closesocket(ServerSocket);
	//cleanup
	WSACleanup();


}