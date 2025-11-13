//sebastian solorzano -- comp networks lab 3a -- nov 2025
// I AM A GENIUS WHO CAN WRITE NETWORKS!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!


#define _WINSOCK_DEPRECATED_NO_WARNINGS //I had to add this because inet_addr() was giving me issues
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
		Sleep(3000);
		return 0;
	}
	printf("succesfull startup\n");
	//same as on server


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
	//same as on server


	//client does not bind

	//connect
	struct sockaddr_in SvrAddr;
	SvrAddr.sin_family = AF_INET;
	SvrAddr.sin_port = htons(27000); //is this choosing its own port? or the one to connect to on the server? do they have to match?
	SvrAddr.sin_addr.s_addr =	inet_addr("127.0.0.1");
		//I know this is a computer's own IP when not connected, but does that mean this only works when going through localhost?
		//if you were trying this with 2 seperate computers (on the same network) would it still work?

	if ((connect(ClientSocket, (struct sockaddr*)&SvrAddr, sizeof(SvrAddr))) == SOCKET_ERROR) {
		//I was having some issues at this stage so I added this
		int er = WSAGetLastError();
		printf("err: %d\n", er);

		closesocket(ClientSocket);
		WSACleanup();
		printf("cout << ERROR: Connection attempted failed << std::endl;");
		Sleep(3000);
		return 0;
	}
	printf("found a connection!\n");
	
	//is there a way to prevent connecting automatically? for example, in games you usually get the choice
	//to browse lobbies and see what there is before choosing one to go to. 
	//the same applies to LAN multiplayer, such as on the Nintendo DS, which I assume works similarily to this?


	
	char killswitch = '0'; //this seemed like the easiest way of preventing infinite loops

	//ignore this
	CARD self = createCard(-1, -1, ADDR * 52);
	CARD opp = createCard(-1, -1, ADDR * 52);

	
	while (killswitch != '-') {

		//recieve
		recv(ClientSocket, &opp, sizeof(opp), 0);
		recv(ClientSocket, &self, sizeof(self), 0);


		//ignore this, just the game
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

		//recieves the killswitch if applicable
		recv(ClientSocket, &killswitch, sizeof(killswitch), 0);

		system("cls");

	}

	printf("ending\n");

	//closesocket
	closesocket(ClientSocket);
	//cleanup
	WSACleanup();


	return 0;
}