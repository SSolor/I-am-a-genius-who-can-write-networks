
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <winsock2.h>
#include <ws2tcpip.h>

#include <stdio.h>
#include <io.h>
#pragma comment(lib, "ws2_32.lib")
#include "Cards.h"


int main(void) {

	//startup
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
		printf("cout << ERROR: Failed to start WSA << std::endl;");
		Sleep(3000);
		return 0;
	}
	printf("succesfull startup\n");

	//socket
	SOCKET ClientSocket;
	ClientSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (ClientSocket == INVALID_SOCKET) {

		WSACleanup();
		printf("cout <<ERROR: Failed to create ServerSocket << std::endl;");
		Sleep(3000);
		return 0;
	}
	printf("succesful socket\n");


	//bind
	//connect
	struct sockaddr_in SvrAddr;
	SvrAddr.sin_family = AF_INET;
	SvrAddr.sin_port = htons(27000);
	SvrAddr.sin_addr.s_addr =	inet_addr("127.0.0.1");
	if ((connect(ClientSocket, (struct sockaddr*)&SvrAddr, sizeof(SvrAddr))) == SOCKET_ERROR) {
		int er = WSAGetLastError();
		printf("err: %d\n", er);

		closesocket(ClientSocket);
		WSACleanup();
		printf("cout << ERROR: Connection attempted failed << std::endl;");
		Sleep(3000);
		return 0;
	}
	printf("found a connection!\n");


	char killswitch = '0';
	CARD self = createCard(-1, -1, ADDR * 52);
	CARD opp = createCard(-1, -1, ADDR * 52);

	//recieve
	while (killswitch != '-') {


		recv(ClientSocket, &opp, sizeof(opp), 0);
		recv(ClientSocket, &self, sizeof(self), 0);

		//printf("%d, %d, %d\n", opp.sui, opp.ran, opp.address);
		//printf("%d, %d, %d\n", self.sui, self.ran, self.address);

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


		recv(ClientSocket, &killswitch, sizeof(killswitch), 0);

			//recv(ConnectionSocket, &msg, sizeof(msg), 0);
		system("cls");

	}

	printf("ending\n");
	//send

	//closesocket
	closesocket(ClientSocket);
	//cleanup
	WSACleanup();

	//sen rec

	return 0;
}