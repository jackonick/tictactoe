#include <iostream>

char const EMPTY = ' ';


char BOARD[3][3] = {
	{EMPTY, EMPTY, EMPTY},
	{EMPTY, EMPTY, EMPTY},
	{EMPTY, EMPTY, EMPTY}
};



void displayBoard(char board[3][3]) { //parameter is just describing that it will take a 9 cell matrix
	std::cout << " 0 1 2 \n";

	for (int row = 0; row < 3; row++) {
		std::cout << "--------" << std::endl;

		for (int col = 0; col < 3; col++) {
			std::cout << board[row][col] << "|";
		}
		std::cout << std::endl;
	}
	
};


void playerInput(int& chosenRow, int& chosenCol, char board[3][3]) {
	while (true) {
		std::cout << "Enter a row and column: ";
		std::cin >> chosenRow >> chosenCol;

		if (chosenRow < 0 || chosenRow > 2 || chosenCol < 0 || chosenCol > 2) {
			std::cout << "Sorry, that cell is out of range.\n";
			continue;
		} 
	
		if (board[chosenRow][chosenCol] != EMPTY) {
			std::cout << "Sorry, that cell is already filled\n";
			continue;
		}
		break;
	}
};


void placeMove(char board[3][3], int row, int col, char symbol) {
	board[row][col] = symbol;
};


char checkWin(char board[3][3]) {
	for (int i = 0; i < 3; i++) {
		if (board[i][0] != EMPTY && board[i][0] == board[i][1] && board[i][1] == board[i][2]) {
			return board[i][0];
		}
	}

	for (int i = 0; i < 3; i++) {
		if (board[0][i] != EMPTY && board[0][i] == board[1][i] && board[1][i] == board[2][i]) {
			return board[0][i];
		}
	}

	if (board[0][0] != EMPTY && board[0][0] == board[1][1] && board[1][1] == board[2][2]) {
		return board[0][0];
	}

	if (board[1][1] != EMPTY && board[0][2] == board[1][1] && board[1][1] == board[2][0]) {
		return board[0][2];
	}

	return EMPTY;
}




int main() {
	int r, c;
	char currentPlayer = 'X';
	
	for (int i = 0; i < 9; i++) {
		displayBoard(BOARD);
		playerInput(r, c, BOARD);
		placeMove(BOARD, r, c, currentPlayer);


		char result = checkWin(BOARD);
		if (result != EMPTY) {
			displayBoard(BOARD);
			std::cout << "Player " << result << " wins!\n";
			return 0;
		}


		if (currentPlayer == 'X') {
			currentPlayer = 'O';
		}
		else {
			currentPlayer = 'X';
		}
	}

	displayBoard(BOARD);
	std::cout << "It's a draw!" << std::endl;

	return 0;
}