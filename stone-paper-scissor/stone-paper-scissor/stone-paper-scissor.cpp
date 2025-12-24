#include<iostream>
#include<cstdlib>
#include<ctime>
using namespace std;
enum enGameChoice { Stone = 1, Paper = 2, Scissor = 3 };
enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };
struct stRoundInfo {                                                    //stores the details of one round            
	short RoundNumber = 0;           //curent round number 
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
	enWinner Winner;
	string WinnerName;
};
struct stGameResult {                                                 //stores the total game result
	short GameRounds = 0;       //total round played
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName;
};
int RandomNumber(int from, int to) {
	return rand() % (to - from + 1) + from;
}
short HowManyRounds() {
	short GameRounds = 1;
	do {
		cout << "How many rounds 1 to 10 ?\n";
		cin >> GameRounds;
	} while (GameRounds < 1 || GameRounds>10);
	return GameRounds;
}
enGameChoice ReadPlayer1Choice() {
	short choice = 1;
	do {
		cout << "Your choice: [1]:Stone , [2]:Paper , [3]:Scissor : ";
		cin >> choice;
	} while (choice < 1 || choice > 3);
	return (enGameChoice)choice;
}
enGameChoice GetComputerChoice() {
	return (enGameChoice)RandomNumber(1, 3);
}
enWinner WhoWinTheRound(stRoundInfo RoundInfo) {
	if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice) {
		return enWinner::Draw;
	}
	switch (RoundInfo.Player1Choice) {  //win the computer
	case enGameChoice::Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper) {
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissor) {
			return enWinner::Computer;
		}
		break;
	case enGameChoice::Scissor:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone) {
			return enWinner::Computer;
		}
		break;
	}
	return enWinner::Player1;
}
string WinnerName(enWinner Winner) {
	string arrWinnerName[3] = { "Player1","Computer","No Winner" };
	return arrWinnerName[Winner - 1];
}
string ChoiceName(enGameChoice Choice) {
	string arrGameChoice[3] = { "Stone", "Paper", "Scissor" };
	return arrGameChoice[Choice - 1];
}
void PrintRoundResult(stRoundInfo RoundInfo) {

	cout << "\n___________________ Round [" << RoundInfo.RoundNumber << "] __________________\n";
	cout << "Player1 Choice: " << ChoiceName(RoundInfo.Player1Choice) << endl;
	cout << "Computer Choice: " << ChoiceName(RoundInfo.ComputerChoice) << endl;
	cout << "Round Winner: [" << RoundInfo.WinnerName << "]\n";
	cout << "-----------------------------------------------------------\n" << endl;

}
enWinner WhoWinTheGame(short Player1WinTimes, short ComputerWinTimes) {
	if (Player1WinTimes > ComputerWinTimes) {
		return enWinner::Player1;
	}
	else if (ComputerWinTimes > Player1WinTimes) {
		return enWinner::Computer;
	}
	else {
		return enWinner::Draw;
	}

}
stGameResult FillGameResult(int GameRounds, short Player1WinTimes, short ComputerWinTimes, short DrawTimes) {

	stGameResult GameResult;

	GameResult.GameRounds = GameRounds;
	GameResult.Player1WinTimes = Player1WinTimes;
	GameResult.ComputerWinTimes = ComputerWinTimes;
	GameResult.DrawTimes = DrawTimes;
	GameResult.GameWinner = WhoWinTheGame(Player1WinTimes, ComputerWinTimes);
	GameResult.WinnerName = WinnerName(GameResult.GameWinner);

	return GameResult;
}
stGameResult PlayGame(short HowManyRounds) {
	stRoundInfo RoundInfo;
	short Player1WinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++) {
		cout << "\nRound [" << GameRound << "] begines\n";

		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice();
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.Winner = WhoWinTheRound(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.Winner);
		//increas win/draw counters
		if (RoundInfo.Winner == enWinner::Player1) {
			Player1WinTimes++;
		}
		else if (RoundInfo.Winner == enWinner::Computer) {
			ComputerWinTimes++;
		}
		else {
			DrawTimes++;
		}
		PrintRoundResult(RoundInfo);

	}
	return FillGameResult(HowManyRounds, Player1WinTimes, ComputerWinTimes, DrawTimes);
}
string Tabs(short NumberOfTabs) {
	string t = "";
	for (int i = 1; i <= NumberOfTabs; i++) {
		t += "\t";

	}
	return t;
}
void ShowGameOverScreen() {
	cout << Tabs(2) << "------------------------------------------------------------\n\n";
	cout << Tabs(2) << "                    +++ G a m e  O v e r +++                \n\n";
	cout << Tabs(2) << "-------------------------------------------------------------\n\n";
}
void SetWinnerScreenColor(enWinner Winner) {
	switch (Winner) {
	case enWinner::Player1:
		system("color 2F");         //turn screen to grean
		break;
	case enWinner::Computer:
		system("color 4F");        //turn screen to read
		cout << "\a";
		break;
	default:                      //turn screen to yellow
		system("color 6F");
	}

}
void ResetScreen() {

	system("cls");
	system("color 0F");

}
void ShowFinalGameResult(stGameResult GameResult) {

	cout << Tabs(2) << "--------------------- [ Game Result ] ______________________\n\n";
	cout << Tabs(2) << "Game Round: " << GameResult.GameRounds << endl;
	cout << Tabs(2) << "Player1 Won Times: " << GameResult.Player1WinTimes << endl;
	cout << Tabs(2) << "Computer Won Times: " << GameResult.ComputerWinTimes << endl;
	cout << Tabs(2) << "Draw Times: " << GameResult.DrawTimes << endl;
	cout << Tabs(2) << "Final Winner: " << GameResult.WinnerName << endl;
	cout << Tabs(2) << "----------------------------------------------------------------\n";

	SetWinnerScreenColor(GameResult.GameWinner);

}
void StartGame() {
	char PlayAgain = 'y';
	do {
		ResetScreen();
		stGameResult GameResult = PlayGame(HowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResult(GameResult);
		cout << endl << Tabs(2) << "Do you want to play again ? Y/N ? ";
		cin >> PlayAgain;

	} while (PlayAgain == 'y' || PlayAgain == 'Y');
}
int main() {
	srand((unsigned)time(NULL));

	StartGame();


	return 0;
}


