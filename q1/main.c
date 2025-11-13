//sebastian solorzano -- comp networks lab 3a -- nov 2025
// I AM A GENIUS WHO CAN WRITE NETWORKS!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!



#include <winsock2.h>
#include <ws2tcpip.h> 
#include <stdio.h>
#pragma comment(lib, "ws2_32.lib") // <- not certain on how this works. why is it like this and not an #include?


#include "Cards.h" //personal thing, you can ignore this
//just wanted to see if I could get a little thing working other than 'hello world'


int main(void) {

	//startup
	WSADATA wsaData;
	if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) { //what does MAKEWORD(2,2) accomplish? what is its purpose?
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
		//I am not sure I get how this works/what it does exactly. what's its relation to SOCKET ?
	SvrAddr.sin_family = AF_INET;
	SvrAddr.sin_addr.s_addr = INADDR_ANY; 
	SvrAddr.sin_port = htons(27000); //what should one do if the port is taken? are there other options besides hardcoding a port?
	if (bind(ServerSocket, (struct sockaddr*)&SvrAddr, sizeof(SvrAddr)) == SOCKET_ERROR)
	{
		closesocket(ServerSocket);
		WSACleanup();
		printf("cout << ERROR: Failed to bind ServerSocket << std::endl;");
		return 0;
	}
	printf("succesfull bind\n");


	//listen
	if (listen(ServerSocket, 1) == SOCKET_ERROR) { //what does the 1 here represent?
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
			//why are the 2nd and 3rd parameters on accept NULL ?
		closesocket(ServerSocket);
		WSACleanup();
		return 0;
	}
	printf("match found!\n");


	//for my onw thing, ignore
	FULLDECK f = initDeck();
	CARD self = f.facedown;
	CARD opp = f.facedown;


	//messed around a bit with send and recieve here, though they both line up
	//here I'm just preventing infinite whiles
	printf("a. play  q. quit\n");
	char in = GetUserInput("aq");

	while (in != 'q') {

		self = drawCard(&f);
		opp = drawCard(&f);
		//sending
		send(ConnectionSocket, &self, sizeof(self),0);
		send(ConnectionSocket, &opp, sizeof(opp), 0);

		//ignore all this, its just game logic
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

		//I made it simple here so the client doesn't send anything but it wouldn't be any differnt really

		//recv(ConnectionSocket, &msg, sizeof(msg), 0);
		system("cls");

	}


	printf("finished\n");
	destroyDeck(&f);

	//closesocket
	closesocket(ConnectionSocket);
	closesocket(ServerSocket);

	//cleanup
	WSACleanup();


	return 0;
}