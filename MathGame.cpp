#include <iostream>
#include <string>
#include <cstdlib>
using namespace std;
enum enOPType {Add = 1, Sub = 2, Multi = 3, Div = 4, MixOP = 5};
enum enDifficult {Easy = 1, Med = 2, Hard = 3, MixLevel = 4};


struct stQuestion {
	enOPType OPType;
	enDifficult Difficulty;
	int GeneratedAnswer = 0;
	int UserAnswer;
	int Number1 = 0;
	int Number2 = 0;
	bool AnswerResult = 0;
};
struct stQuiz {
	stQuestion QuestionList[100];
	enOPType OPType;
	enDifficult Difficulty;
	short NumOfQuestions = 0;
	short NumOfRightAnswers = 0;
	short NumOfWrongAnswers = 0;
	bool isPass;
};

int RandomNumber(int From, int To)
{
	int Num = rand() % (To - From + 1) + From;
	return Num;
}

enDifficult ReadDifficulty()
{
	short Difficulty = 0;
	do
	{
		cout << "Enter questions level [1] Easy, [2] Med, [3] Hard, [4] Mix ? " << endl;
		cin >> Difficulty;
	} while (Difficulty < 1 || Difficulty> 4);

	return (enDifficult)Difficulty;
}

enOPType ReadOpType()
{
	short OPType = 0;
	do
	{
		cout << "Enter operation type [1] Add, [2] Sub, [3] Multi, [4] Div, [5] Mix ? " << endl;
		cin >> OPType;
	} while (OPType < 1 || OPType> 5);

	return (enOPType)OPType;
}

short HowManyQuestions()
{
	short QuestionsNumber = 1;
	do
	{
		cout << "How Many Questions you want to answer (1 to 20)? " << endl;
		cin >> QuestionsNumber;
	} while (QuestionsNumber < 1 || QuestionsNumber> 20);

	return QuestionsNumber;
}

int SimpleCalculater(int Number1, int Number2, enOPType OPType)
{
	switch (OPType)
	{
	case enOPType::Add:
		return Number1 + Number2;
	case enOPType::Sub:
		return Number1 - Number2;
	case enOPType::Multi:
		return Number1 * Number2;
	case enOPType::Div:
		return Number1 / Number2;

	default:
		return Number1 + Number2;
	}
}

stQuestion GenerateQuestion(enDifficult Difficulty, enOPType OPType)
{
	stQuestion Question;

	if (OPType == enOPType::MixOP)
		OPType = enOPType(RandomNumber(1, 5));

	if (Difficulty == enDifficult::MixLevel)
		Difficulty = (enDifficult)RandomNumber(1, 4);

	Question.OPType = OPType;
	Question.Difficulty = Difficulty;

	switch (Difficulty)
	{
	case enDifficult::Easy:
		Question.Number1 = RandomNumber(1, 10);
		Question.Number2 = RandomNumber(1, 10);
		Question.GeneratedAnswer = SimpleCalculater(Question.Number1, Question.Number2, OPType);
		return Question;

	case enDifficult::Med:
		Question.Number1 = RandomNumber(10, 50);
		Question.Number2 = RandomNumber(10, 50);
		Question.GeneratedAnswer = SimpleCalculater(Question.Number1, Question.Number2, OPType);
		return Question;

	case enDifficult::Hard:
		Question.Number1 = RandomNumber(50, 100);
		Question.Number2 = RandomNumber(50, 100);
		Question.GeneratedAnswer = SimpleCalculater(Question.Number1, Question.Number2, OPType);
		return Question;
	}

}

void GenerateQuizQuestions(stQuiz &Quiz)
{
	for (short Question = 0; Question < Quiz.NumOfQuestions; Question++)
	{
		Quiz.QuestionList[Question] = GenerateQuestion(Quiz.Difficulty, Quiz.OPType);
	}
}

string GetOPType(enOPType OPType)
{
	switch (OPType)
	{
	case enOPType::Add:
		return "+";
	case enOPType::Sub:
		return "-";
	case enOPType::Multi:
		return "*";
	case enOPType::Div:
		return "/";
	case enOPType::MixOP:
		return "Mix";
	default:
		return "Invalid OP Type";
	}
}

void PrintQuestion(stQuiz Quiz, short CurrentQuestion)
{
	cout << "\n\n\nQuestion [" << CurrentQuestion + 1 << "/" << Quiz.NumOfQuestions << "]" << endl;

	cout << "\n\n" << Quiz.QuestionList[CurrentQuestion].Number1;
	cout << "\n" << Quiz.QuestionList[CurrentQuestion].Number2; 
	cout << GetOPType(Quiz.QuestionList[CurrentQuestion].OPType);
	cout << "\n____________________\n";
}

int ReadUserAnswer()
{
	int Answer = 0;
	cin >> Answer;
	return Answer;
}

void ScreenColor(bool Answer)
{
	if (Answer)
	{
		system("color 2F");
	}

	else
	{
		cout << "\a";
		system("color 4F");
	}

}

void PrintCorrection(bool Answer, int RightAnswer)
{
	ScreenColor(Answer);

	if (Answer)
		cout << "\nRight answer :-)";
	else
	{
		cout << "\nWrong answer :-(";
		cout << "\nThe right answer is: " << RightAnswer;
	}
}

void CorrectAnswer(stQuiz &Quiz, short CurrentQuestion)
{
	Quiz.QuestionList[CurrentQuestion].AnswerResult = Quiz.QuestionList[CurrentQuestion].GeneratedAnswer == Quiz.QuestionList[CurrentQuestion].UserAnswer;

	if (Quiz.QuestionList[CurrentQuestion].AnswerResult)
		Quiz.NumOfRightAnswers++;
	else
		Quiz.NumOfWrongAnswers++;

	PrintCorrection(Quiz.QuestionList[CurrentQuestion].AnswerResult, Quiz.QuestionList[CurrentQuestion].GeneratedAnswer);
}

void ReadAndCorrectQuizQuestion(stQuiz& Quiz)
{
	for (short CurrentQuestion = 0; CurrentQuestion < Quiz.NumOfQuestions; CurrentQuestion++)
	{
		PrintQuestion(Quiz, CurrentQuestion);
		Quiz.QuestionList[CurrentQuestion].UserAnswer = ReadUserAnswer();
		CorrectAnswer(Quiz, CurrentQuestion);

		Quiz.isPass = Quiz.NumOfRightAnswers >= Quiz.NumOfWrongAnswers;
	}
}

void ClearScreen()
{
	system("cls");
	system("color 0F");
}

void FailOrPassPrint(bool isPass)
{
	cout << "\n\n\n\n________________________________________________";

	cout << "\n  Final result is ";
	if (isPass)
		cout << "Pass :-)";
	else
		cout << "Fail :-(";

}

string GetQuestionLevel(enDifficult Difficult)
{
	string arrDifficult[4] = {"Easy", "Med", "Hard", "Mix"};
	return arrDifficult[short(Difficult) - 1];
}

void PrintFinalQuizResults(stQuiz Quiz)
{

	FailOrPassPrint(Quiz.isPass);
	cout << "\n________________________________________________";
	cout << "\nNumber of questions: " << Quiz.NumOfQuestions;
	cout << "\nQuestions level    : " << GetQuestionLevel(Quiz.Difficulty);
	cout << "\nOP type            : " << GetOPType(Quiz.OPType);
	cout << "\nNumber of right answers: " << Quiz.NumOfRightAnswers;
	cout << "\nNumber of wrong answers: " << Quiz.NumOfWrongAnswers;
	cout << "\n________________________________________________";
}

void StartMathGame()
{
	char PlayMore = 'Y';

	stQuiz Quiz;
	do
	{
		ClearScreen();

		Quiz.NumOfQuestions = HowManyQuestions();
		Quiz.Difficulty = ReadDifficulty();
		Quiz.OPType = ReadOpType();

		GenerateQuizQuestions(Quiz);
		ReadAndCorrectQuizQuestion(Quiz);

		PrintFinalQuizResults(Quiz);

		cout << "\n\nDo you want to play again? Y/N? ";
		cin >> PlayMore;

	} while (PlayMore == 'Y' || PlayMore == 'y');
}

int main()
{
	srand((unsigned)time(NULL));

	StartMathGame();
}