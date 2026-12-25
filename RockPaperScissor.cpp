#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>
using namespace std;
enum enRockPaperScissors { Rock = 1, Paper = 2, Scissors = 3};
enum enWinOrLose {Win = 1, Lose = 0, Draw = 2};

struct stGameStatus 
{
	short NumOfRounds;
	short PlayerWins = 0;
	short ComputerWins = 0;
	short DrawTimes = 0;
	string FinalWinner;
};

int ReadNumberInRange(string Message, int From, int To)
{
	int Number = 0;

	do
	{
		cout << Message << endl;
		cin >> Number;
	} while (Number < From || Number > To);

	return Number;
}

int RandomNumber(int From, int To)
{
	int randNum = rand() % (To - From + 1) + From;

	return randNum;
}

enRockPaperScissors ReadPlayerChoice()
{
	int Choice = ReadNumberInRange("Your Choice: [1]:Stone, [2]:Paper, [3]:Scissors? ", 1, 3);
	return (enRockPaperScissors)Choice;
}

enRockPaperScissors GenerateComputerChoice()
{
	int ComputerChoice = RandomNumber(1, 3);
	return (enRockPaperScissors)ComputerChoice;
}

enWinOrLose CheckRoundWinner(enRockPaperScissors PlayerChoice, enRockPaperScissors ComputerChoice)
{

	if (PlayerChoice == ComputerChoice)
	{
		system("color 6F");
		return enWinOrLose::Draw;
	}

	else if (PlayerChoice == enRockPaperScissors::Rock)
	{
		if (ComputerChoice == enRockPaperScissors::Scissors)
		{
			system("color 2F");
			return enWinOrLose::Win;
		}
		else
		{
			system("color 4F");
			cout << "\a";
			return enWinOrLose::Lose;
		}
	}

	else if (PlayerChoice == enRockPaperScissors::Paper)
	{
		if (ComputerChoice == enRockPaperScissors::Rock)
		{
			system("color 2F");
			return enWinOrLose::Win;
		}
		else
		{
			system("color 4F");
			cout << "\a";
			return enWinOrLose::Lose;
		}
	}

	else
	{
		if (ComputerChoice == enRockPaperScissors::Paper)
		{
			system("color 2F");
			return enWinOrLose::Win;
		}
		else
		{
			system("color 4F");
			cout << "\a";
			return enWinOrLose::Lose;
		}
	}
}

string GetStringFromChoice(enRockPaperScissors Choice)
{
	switch(Choice)
	{
	case enRockPaperScissors::Rock:
		return "Rock";

	case enRockPaperScissors::Paper:
		return "Paper";

	case enRockPaperScissors::Scissors:
		return "Scissors";

	default:
		return "undefined";
	}
}

string GetStringFromResult(enWinOrLose Result)
{
	switch (Result)
	{
	case enWinOrLose::Win:
		return "[Player]";
	case enWinOrLose::Lose:
		return "[Computer]";
	case enWinOrLose::Draw:
		return "[No winner]";
	default:
		return "undefined winner";
	}
}

void RoundWinnerCalculation(enWinOrLose Result, stGameStatus &GameStatus)
{
	switch (Result)
	{
	case enWinOrLose::Win:
		++GameStatus.PlayerWins;
		break;
	case enWinOrLose::Lose:
		++GameStatus.ComputerWins;
		break;
	default:
		++GameStatus.DrawTimes;
		break;
	}
}

void RoundProcess(stGameStatus &GameStatus)
{
	for (int i = 1; i <= GameStatus.NumOfRounds; i++)
	{
		cout << "Round " << i << " begins: " << endl;

		enRockPaperScissors PlayerChoice = ReadPlayerChoice();
		enRockPaperScissors ComputerChoice = GenerateComputerChoice();
		enWinOrLose Result = CheckRoundWinner(PlayerChoice, ComputerChoice);

		RoundWinnerCalculation(Result, GameStatus);

		cout << "\n\n____________Round [" << i << "] ________________" << endl;
		cout << "\nPlayer Choice: " << GetStringFromChoice(PlayerChoice) << endl;
		cout << "Computer choice: " << GetStringFromChoice(ComputerChoice) << endl;
		cout << "Round winner   : " << GetStringFromResult(Result) << endl;
		cout << "\n\n\n";
	}
}

string GetWinnerName(stGameStatus GameStatus)
{
	if (GameStatus.ComputerWins > GameStatus.PlayerWins)
	{
		return "Computer";
	}
	else if (GameStatus.ComputerWins < GameStatus.PlayerWins)
	{
		return "Player";
	}

	return "Draw";
}

void PrintFinalResults(stGameStatus GameStatus)
{
	cout << "\n";
	cout << "\t\t\t_________________________________________________________________" << endl;
	cout << "\n\t\t\t                      ++ G A M E   O V E R ++                    " << endl;
	cout << "\t\t\t_________________________________________________________________" << endl;
	cout << "\n\t\t\t_______________________ [Game Results] __________________________" << endl;
	cout << "\t\t\tGame Rounds        :  " << GameStatus.NumOfRounds << endl;
	cout << "\t\t\tPlayer1 won times  :  " << GameStatus.PlayerWins << endl;
	cout << "\t\t\tComputer won times :  " << GameStatus.ComputerWins << endl;
	cout << "\t\t\tDraw times         :  " << GameStatus.DrawTimes << endl;
	cout << "\t\t\tFinal Winner       :  " << GetWinnerName(GameStatus) << endl;
	
}

bool AskToResetGame()
{
	char ResetAsker;
	cout << "\nDo you wanna play again? Y/N? ";
	cin >> ResetAsker;

	switch (ResetAsker)
	{
	case 'Y':
	case 'y':
		return 1;
		
	case 'N':
	case 'n':
		return 0;
	}
}

void StartGame()
{
	do
	{
		stGameStatus GameStatus;
		GameStatus.NumOfRounds = ReadNumberInRange("Please enter how many rounds from 1 to 10?", 1, 10);

		RoundProcess(GameStatus);
		PrintFinalResults(GameStatus);
	} while (AskToResetGame());

}

int main()
{
	srand((unsigned)time(NULL));

	StartGame();
}