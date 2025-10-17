#include <iostream>
#include <cstdlib>
using namespace std;

enum enGameChoice { Stone = 1, Paper = 2, Scissors = 3 };

enum enWinner { Player1 = 1, Computer = 2, Draw = 3 };

struct stRoundInfo
{
	short RoundNumber = 0;
	enGameChoice Player1Choice;
	enGameChoice ComputerChoice;
	enWinner RoundWinner;
	string WinnerName;
};

struct stGameResults
{
	short GameRounds = 0;
	short Player1WinTimes = 0;
	short ComputerWinTimes = 0;
	short DrawTimes = 0;
	enWinner GameWinner;
	string WinnerName = "";
};

short ReadHowManyRounds()
{
	short Rounds = 0;

	do
	{
		cout << "How many rounds 1 to 10 ? ";
		cin >> Rounds;
	} while (Rounds < 1 || Rounds > 10);

	return Rounds;
}

enGameChoice ReadPlayer1Choice(string Message)
{
	short Choice = 0;

	cout << Message;
	cin >> Choice;

	return (enGameChoice)Choice;
}

int RandomNumber(int From, int To)
{
	int randomNum = rand() % (To - From + 1) + From;
	return randomNum;
}

enGameChoice GetComputerChoice()
{
	return (enGameChoice)RandomNumber(1, 3);
}

enWinner Winner(stRoundInfo RoundInfo)
{
	if (RoundInfo.Player1Choice == RoundInfo.ComputerChoice)
		return enWinner::Draw;

	switch (RoundInfo.Player1Choice)
	{
	case Stone:
		if (RoundInfo.ComputerChoice == enGameChoice::Paper)
			return enWinner::Computer;
		break;
	case Paper:
		if (RoundInfo.ComputerChoice == enGameChoice::Scissors)
			return enWinner::Computer;
		break;
	case Scissors:
		if (RoundInfo.ComputerChoice == enGameChoice::Stone)
			return enWinner::Computer;
		break;
	}

	return enWinner::Player1;
}

string WinnerName(enWinner Winner)
{
	string WinnerName[3] = { "Player1", "Computer", "No Winner" };
	return WinnerName[Winner - 1];
}

string ChoiceName(enGameChoice Choice)
{
	string arrChoice[3] = { "Stone", "Paper", "Scissors" };
	return arrChoice[Choice - 1];
}

void SetWinnerScreenColor(enWinner Winner)
{
	switch (Winner)
	{
	case enWinner::Player1:
		system("color 2F"); //turn screen to Green
		break;
	case enWinner::Computer:
		system("color 4F"); //turn screen to Red
		cout << "\a";
		break;
	default:
		system("color 6F"); //turn screen to Yellow
	}
}

void RoundResults(stRoundInfo RoundInfo)
{
	cout << "\n______________________Round [" << RoundInfo.RoundNumber << "]______________________\n";
	cout << "\nPlayer1  Choice: " << ChoiceName(RoundInfo.Player1Choice);
	cout << "\nComputer Choice: " << ChoiceName(RoundInfo.ComputerChoice);
	cout << "\nRound Winer    : [" << WinnerName(RoundInfo.RoundWinner) << "]";
	cout << "\n___________________________\n";

	SetWinnerScreenColor(RoundInfo.RoundWinner);
}

enWinner WhoWinnerGame(short Player1, short Computer)
{
	if (Player1 > Computer)
		return enWinner::Player1;
	else if (Computer > Player1)
		return enWinner::Computer;
	else
		return enWinner::Draw;
}

stGameResults FillGameResults(short GameRounds, short Player1WinTimes, short ComputerWinTimes, short DrawTimes)
{
	stGameResults GameResults;

	GameResults.GameRounds = GameRounds;
	GameResults.Player1WinTimes = Player1WinTimes;
	GameResults.ComputerWinTimes = ComputerWinTimes;
	GameResults.DrawTimes = DrawTimes;
	GameResults.GameWinner = WhoWinnerGame(Player1WinTimes, ComputerWinTimes);
	GameResults.WinnerName = WinnerName(GameResults.GameWinner);

	return GameResults;
}

stGameResults PlayGame(short HowManyRounds)
{
	stRoundInfo RoundInfo;
	short PlayerWinTimes = 0, ComputerWinTimes = 0, DrawTimes = 0;

	for (short GameRound = 1; GameRound <= HowManyRounds; GameRound++)
	{
		cout << "\nRound [" << GameRound << "] begins:\n";
		RoundInfo.RoundNumber = GameRound;
		RoundInfo.Player1Choice = ReadPlayer1Choice("Your choice: [1]:Stone, [2]:Paper, [3]:Scissors ? ");
		RoundInfo.ComputerChoice = GetComputerChoice();
		RoundInfo.RoundWinner = Winner(RoundInfo);
		RoundInfo.WinnerName = WinnerName(RoundInfo.RoundWinner);

		if (RoundInfo.RoundWinner == enWinner::Player1)
			++PlayerWinTimes;
		else if (RoundInfo.RoundWinner == enWinner::Computer)
			++ComputerWinTimes;
		else
			++DrawTimes;

		RoundResults(RoundInfo);
	}

	return FillGameResults(HowManyRounds, PlayerWinTimes, ComputerWinTimes, DrawTimes);
}

void ResetScreen()
{
	system("cls");
	system("color 0F");
}

string Tabs(short NumberOfTabs)
{
	string t = "";
	for (int i = 1; i < NumberOfTabs; i++)
	{
		t = t + "\t";
	}
	return t;
}

void ShowGameOverScreen()
{
	cout << Tabs(2) <<
		"__________________________________________________________\n\n";
	cout << Tabs(4) << " +++ G a m e O v e r++ + \n";
	cout << Tabs(2) <<
		"__________________________________________________________\n\n";
}

void ShowFinalGameResults(stGameResults GameResults)
{
	cout << Tabs(2) << "_____________________ [Game Results]_____________________\n\n";
	cout << Tabs(2) << "Game Rounds : " <<
		GameResults.GameRounds << endl;
	cout << Tabs(2) << "Player1 won times : " <<
		GameResults.Player1WinTimes << endl;
	cout << Tabs(2) << "Computer won times : " <<
		GameResults.ComputerWinTimes << endl;
	cout << Tabs(2) << "Draw times : " <<
		GameResults.DrawTimes << endl;
	cout << Tabs(2) << "Final Winner : " <<
		GameResults.WinnerName << endl;
	cout << Tabs(2) <<
		"___________________________________________________________\n";
	SetWinnerScreenColor(GameResults.GameWinner);
}

void StartGame()
{
	char PlayAgain = 'Y';
	do
	{
		ResetScreen();
		stGameResults GameResults = PlayGame(ReadHowManyRounds());
		ShowGameOverScreen();
		ShowFinalGameResults(GameResults);
		cout << endl << Tabs(3) << "Do you want to play again? Y/N? ";
		cin >> PlayAgain;
	} while (PlayAgain == 'Y' || PlayAgain == 'y');
}

int main()
{
	srand((unsigned)time(NULL));
	StartGame();

	return 0;
}