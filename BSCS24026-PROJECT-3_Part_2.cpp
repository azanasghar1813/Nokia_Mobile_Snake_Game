#include <conio.h>
#include <iostream>
#include<math.h>
#include<windows.h>
#include <cstdlib> 
#include <ctime> 

using namespace std;

#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

void gotoRowCol(int rpos, int cpos)

{
	COORD scrn;
	HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
	scrn.X = cpos;
	scrn.Y = rpos;
	SetConsoleCursorPosition(hOutput, scrn);
}

void color(int k)

{

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	SetConsoleTextAttribute(hConsole, k);

}

void hideConsoleCursor()

{

	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

	CONSOLE_CURSOR_INFO cursorInfo;

	GetConsoleCursorInfo(hConsole, &cursorInfo);

	cursorInfo.bVisible = false;

	SetConsoleCursorInfo(hConsole, &cursorInfo);

}

void getRowColbyLeftClick(int& rpos, int& cpos)

{

	HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);

	DWORD Events;

	INPUT_RECORD InputRecord;

	SetConsoleMode(hInput, ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT |

		ENABLE_EXTENDED_FLAGS);

	do

	{

		ReadConsoleInput(hInput, &InputRecord, 1, &Events);

		if (InputRecord.Event.MouseEvent.dwButtonState ==

			FROM_LEFT_1ST_BUTTON_PRESSED)

		{

			cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;

			rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;

			break;

		}

	} while (true);

}

void drawLine(int p1r, int p1c, int p2r, int p2c, double alpha, char sym)
{
	for (double a = 0; a <= 1; a += alpha)
	{
		int prow = round((1 - a) * p1r + a * p2r);
		int pcol = round((1 - a) * p1c + a * p2c);

		gotoRowCol(prow, pcol);
		cout << sym;
	}
}

void DrawBox()
{
	char sym = -37;
	double alpha = 0.001;
	int left_top_corner[2] = { 0,10 };
	int right_top_corner[2] = { 0,110 };
	int left_bottom_corner[2] = { 32,10 };
	int right_bottom_corner[2] = { 32,110 };

	drawLine(left_top_corner[0], left_top_corner[1], right_top_corner[0], right_top_corner[1], alpha, sym);
	drawLine(right_top_corner[0], right_top_corner[1], right_bottom_corner[0], right_bottom_corner[1], alpha, sym);
	drawLine(right_bottom_corner[0], right_bottom_corner[1], left_bottom_corner[0], left_bottom_corner[1], alpha, sym);
	drawLine(left_bottom_corner[0], left_bottom_corner[1], left_top_corner[0], left_top_corner[1], alpha, sym);

	gotoRowCol(12, 114);
	cout << "# Score=1";

	gotoRowCol(14, 114);
	cout << "* Score=5";


}


struct Position
{
	int row_i;
	int col_i;
};

struct Snake
{
	Position* Pos;
	int size;
	char sym;
	int score;
	int direction;
	char Left_Key, Right_Key, Up_Key, Down_Key;
	bool alive;
};

bool valid_Food_Cordinates(Position& food_position, Snake& snake1,Snake& snake2)
{
	for (int i = 0; i < snake1.size; i++)
	{
		if (snake1.Pos[i].row_i and snake1.Pos[i].col_i == food_position.col_i)
		{
			return false;
		}
	}

	for (int i = 0; i < snake2.size; i++)
	{
		if (snake2.Pos[i].row_i and snake2.Pos[i].col_i == food_position.col_i)
		{
			return false;
		}
	}
	return true;
}

void generate_Food(Position& food_position, Snake& snake1,Snake& snake2, int rows, int cols, char& food_sym, int& food_score)
{
	do {
		food_position.row_i = 1 + rand() % (rows - 2);
		food_position.col_i = 11 + rand() % (cols - 11);
	} while (valid_Food_Cordinates(food_position, snake1,snake2) == false);

	if (rand() % 10 < 3)
	{
		food_sym = '*';
		food_score = 5;
	}
	else {
		food_sym = '#';
		food_score = 1;
	}
}

void init(Snake& snake1,Snake& snake2, Position& food_position, char food_sym, int& Rows, int& Cols, int& food_score)
{
	Rows = 32;
	Cols = 110;

	snake1.sym = 'O';
	snake1.size = 3;
	snake1.Pos = new Position[snake1.size]{};

	snake1.Pos[0].row_i = Rows / 2;   snake1.Pos[0].col_i = Cols / 2 - 1;
	snake1.Pos[1].row_i = Rows / 2;   snake1.Pos[0].col_i = Cols / 2;
	snake1.Pos[2].row_i = Rows / 2;   snake1.Pos[0].col_i = Cols / 2 + 1;


	snake1.direction = RIGHT;
	snake1.score = 0;
	snake1.Left_Key = 75;
	snake1.Right_Key = 77;
	snake1.Up_Key = 72;
	snake1.Down_Key = 80;


	snake2.sym = 'O';
	snake2.size = 3;
	snake2.Pos = new Position[snake2.size]{};

	snake2.Pos[0].row_i = Rows / 2;   snake2.Pos[0].col_i = Cols / 2 + 20;
	snake2.Pos[1].row_i = Rows / 2;   snake2.Pos[1].col_i = Cols / 2 + 21;
	snake2.Pos[2].row_i = Rows / 2;   snake2.Pos[2].col_i = Cols / 2 + 22;

	snake2.direction = LEFT;
	snake2.score = 0;
	snake2.Left_Key = 97;
	snake2.Right_Key = 100;
	snake2.Up_Key = 119;
	snake2.Down_Key = 115;
	snake2.alive = true;

	generate_Food(food_position, snake1,snake2, Rows, Cols, food_sym, food_score);

}

void display_snake(Snake& snake)
{
	for (int i = 0; i < snake.size; i++)
	{
		gotoRowCol(snake.Pos[i].row_i, snake.Pos[i].col_i);
		if (i == 0)
		{
			cout << '@';
		}
		else
		{
			cout << 'o';
		}
	}
}

void erase_snake(Snake& snake, char sym = ' ')
{
	for (int i = 0; i < snake.size; i++)
	{
		gotoRowCol(snake.Pos[i].row_i, snake.Pos[i].col_i);
		cout << ' ';
	}
}

void move_snake(Snake& snake, int rows, int cols)
{
	for (int i = snake.size - 1; i > 0; i--)
	{
		snake.Pos[i] = snake.Pos[i - 1];
	}

	switch (snake.direction)
	{
	case UP:
		snake.Pos[0].row_i--;
		if (snake.Pos[0].row_i < 1)
			snake.Pos[0].row_i = 31;
		break;
	case DOWN:
		snake.Pos[0].row_i++;
		if (snake.Pos[0].row_i > 31)
			snake.Pos[0].row_i = 1;
		break;
	case LEFT:
		snake.Pos[0].col_i--;
		if (snake.Pos[0].col_i < 11)
			snake.Pos[0].col_i = 109;
		break;
	case RIGHT:
		snake.Pos[0].col_i++;
		if (snake.Pos[0].col_i > 109)
			snake.Pos[0].col_i = 11;
		break;
	}
}

void change_Direction(Snake& snake1, char key_pressed)
{
	int new_Direction = 0;
	switch (key_pressed)
	{
	case 72:
		new_Direction = UP;
		break;
	case 75:
		new_Direction = LEFT;
		break;
	case 77:
		new_Direction = RIGHT;
		break;
	case 80:
		new_Direction = DOWN;
		break;
	}

	snake1.direction = new_Direction;
}

void change_Direction_WASD(Snake& snake2, char key_pressed)
{
	int new_Direction = 0;
	switch (key_pressed)
	{
	case 119:
		new_Direction = UP;
		break;
	case 97:
		new_Direction = LEFT;
		break;
	case 100:
		new_Direction = RIGHT;
		break;
	case 115:
		new_Direction = DOWN;
		break;
	}
	
	snake2.direction = new_Direction;
}

void display_Food(const Position& food_position, char food_sym)
{
	gotoRowCol(food_position.row_i, food_position.col_i);
	cout << food_sym;
}

bool food_Eaten(Snake& snake, Position& food_position)
{
	return snake.Pos[0].row_i == food_position.row_i and snake.Pos[0].col_i == food_position.col_i;
}

void increase_Score_and_Snake(Snake& snake)
{

	Position* p_Pos = snake.Pos;

	snake.size++;

	snake.Pos = new Position[snake.size];

	for (int i = 0; i < snake.size - 1; i++)
		snake.Pos[i] = p_Pos[i];

	snake.Pos[snake.size - 1] = p_Pos[snake.size - 2];

}

void display_Score_Snake1(const Snake& snake1)
{
	gotoRowCol(16, 114);
	cout <<"Score1: " << snake1.score;
}

void display_Score_Snake2(const Snake& snake2)
{
	gotoRowCol(18, 114);
	cout << "Score2: " << snake2.score;
}

bool kill_Itself(const Snake& snake)
{
	for (int i = 1; i < snake.size; i++)
	{
		if (snake.Pos[0].row_i == snake.Pos[i].row_i &&
			snake.Pos[0].col_i == snake.Pos[i].col_i)
		{
			return true;
		}
	}
	return false;
}

void draw_GameOver()
{
	char sym = -37;
	double alpha = 0.001;
	int left_top_corner[2] = { 13,50 };
	int right_top_corner[2] = { 13,72 };
	int left_bottom_corner[2] = { 19,50 };
	int right_bottom_corner[2] = { 19,72 };

	drawLine(left_top_corner[0], left_top_corner[1], right_top_corner[0], right_top_corner[1], alpha, sym);
	drawLine(right_top_corner[0], right_top_corner[1], right_bottom_corner[0], right_bottom_corner[1], alpha, sym);
	drawLine(right_bottom_corner[0], right_bottom_corner[1], left_bottom_corner[0], left_bottom_corner[1], alpha, sym);
	drawLine(left_bottom_corner[0], left_bottom_corner[1], left_top_corner[0], left_top_corner[1], alpha, sym);

}

void printInfo()
{
	gotoRowCol(2, 16);
	cout << "--- Player 1 Keys ---";

	gotoRowCol(5, 25);
	cout << "W";
	gotoRowCol(8, 25);
	cout << "S";
	gotoRowCol(8, 13);
	cout << "A";
	gotoRowCol(8, 37);
	cout << "D";


	gotoRowCol(2, 85);
	cout << "--- Player 2 Keys ---";

	gotoRowCol(5, 95);
	cout << "UP";
	gotoRowCol(8, 95);
	cout << "DOWN";
	gotoRowCol(8, 83);
	cout << "LEFT";
	gotoRowCol(8, 107);
	cout << "RIGHT";


	gotoRowCol(14, 45);
	cout << "==================================" << endl;
	gotoRowCol(16, 45);
	cout << "--- PRESS SPACE TO START GAME ---" << endl;
	gotoRowCol(18, 45);
	cout << "==================================" << endl;

}

int main()
{
	bool playAgain = false;
	do {
		Snake snake1;
		Snake snake2;

		Position food_position;
		char food_sym = '#';
		int food_score;

		int rows = 35;
		int cols = 129;

		char player[2][20];

		cout << "Enter Player 1 Name: ";
		cin >> player[0];
		cout << "Enter Player 2 Name: ";
		cin >> player[1];

		system("cls");

		printInfo();

		_getch();
		int timer = 150;

		srand(time(NULL));
		system("cls");
		hideConsoleCursor();
		DrawBox();

		init(snake1, snake2, food_position, food_sym, rows, cols, food_score);


		color(10);
		display_snake(snake1);

		color(12);
		display_snake(snake2);

		color(7);
		display_Food(food_position, food_sym);

		while (true)
		{
			gotoRowCol(1, 53);
			cout << "Time: " << timer;

			if (_kbhit())
			{
				char key_pressed = _getch();
				if (key_pressed == -32 || key_pressed == 0)
				{
					key_pressed = _getch();
					change_Direction(snake1, key_pressed);
				}
				else
				{
					change_Direction_WASD(snake2, key_pressed);
				}
			}

			erase_snake(snake1);
			move_snake(snake1, rows, cols);
			color(10);
			display_snake(snake1);
			erase_snake(snake2);
			move_snake(snake2, rows, cols);
			color(12);
			display_snake(snake2);

			color(7);


			if (food_Eaten(snake1, food_position))
			{
				snake1.score += food_score;
				increase_Score_and_Snake(snake1);
				generate_Food(food_position, snake1, snake2, rows, cols, food_sym, food_score);
				display_Food(food_position, food_sym);
			}

			if (food_Eaten(snake2, food_position))
			{
				snake2.score += food_score;
				increase_Score_and_Snake(snake2);
				generate_Food(food_position, snake1, snake2, rows, cols, food_sym, food_score);
				display_Food(food_position, food_sym);
			}

			display_Score_Snake1(snake1);
			display_Score_Snake2(snake2);

			Sleep(100);
			timer--;

			if (timer <= 0 || kill_Itself(snake1) || kill_Itself(snake2))
			{
				system("cls");
				DrawBox();
				draw_GameOver();
				gotoRowCol(15, 53);
				cout << "--- GAME OVER ---";
				gotoRowCol(16, 55);
				cout << "Player-1: " << snake1.score;
				gotoRowCol(17, 55);
				cout << "Player-2: " << snake2.score;

				if (snake1.score > snake2.score)
				{
					gotoRowCol(8, 51);
					cout << "====================";
					gotoRowCol(10, 53);
					cout << player[0] << " wins!";
					gotoRowCol(12, 51);
					cout << "====================";
				}
				else if (snake2.score > snake1.score)
				{
					gotoRowCol(8, 51);
					cout << "====================";
					gotoRowCol(10, 53);
					cout << player[1] << " wins!";
					gotoRowCol(12, 51);
					cout << "====================";
				}
				else
				{
					gotoRowCol(8, 51);
					cout << "====================";
					gotoRowCol(10, 53);
					cout << "It's Tie (o_o)!";
					gotoRowCol(12, 51);
					cout << "====================";
				}
				break;
			}
			Sleep(100);
		}

		_getch();

		system("cls");

		gotoRowCol(14, 45);
		cout << "==================================";
		gotoRowCol(16, 45);
		cout << "Do you want to play again? (Y/N):";
		gotoRowCol(18, 45);
		cout << "==================================" ;

		char ans = 'n';
		ans = _getch();
		if (ans == 'Y' || ans == 'y')
		{
			playAgain = true; 
		}
		else
		{
			playAgain = false;
		}
		system("cls");
	}while (playAgain);


	system("cls");

	gotoRowCol(14, 45);
	cout << "==================================";
	gotoRowCol(16, 45);
	cout << "-- Thanks for playing my game --";
	gotoRowCol(18, 45);
	cout << "==================================";

	_getch();
	_getch();

	return 0;
}

