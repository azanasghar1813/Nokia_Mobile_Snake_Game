//#include <conio.h>
//#include <iostream>
//#include<math.h>
//#include<windows.h>
//#include <cstdlib> 
//#include <ctime> 
//
//using namespace std;
//
//#define UP 1
//#define DOWN 2
//#define LEFT 3
//#define RIGHT 4
//
//void gotoRowCol(int rpos, int cpos)
//
//{
//
//	COORD scrn;
//
//	HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
//
//	scrn.X = cpos;
//
//	scrn.Y = rpos;
//
//	SetConsoleCursorPosition(hOutput, scrn);
//
//}
//
//void color(int k)
//
//{
//
//	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
//
//	SetConsoleTextAttribute(hConsole, k);
//
//}
//
//void hideConsoleCursor()
//
//{
//
//	HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
//
//	CONSOLE_CURSOR_INFO cursorInfo;
//
//	GetConsoleCursorInfo(hConsole, &cursorInfo);
//
//	cursorInfo.bVisible = false;
//
//	SetConsoleCursorInfo(hConsole, &cursorInfo);
//
//}
//
//void getRowColbyLeftClick(int& rpos, int& cpos)
//
//{
//
//	HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
//
//	DWORD Events;
//
//	INPUT_RECORD InputRecord;
//
//	SetConsoleMode(hInput, ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT |
//
//		ENABLE_EXTENDED_FLAGS);
//
//	do
//
//	{
//
//		ReadConsoleInput(hInput, &InputRecord, 1, &Events);
//
//		if (InputRecord.Event.MouseEvent.dwButtonState ==
//
//			FROM_LEFT_1ST_BUTTON_PRESSED)
//
//		{
//
//			cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;
//
//			rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;
//
//			break;
//
//		}
//
//	} while (true);
//
//}
//
//void drawLine(int p1r, int p1c, int p2r, int p2c, double alpha, char sym)
//{
//	for (double a = 0; a <= 1; a += alpha)
//	{
//		int prow = round((1 - a) * p1r + a * p2r);
//		int pcol = round((1 - a) * p1c + a * p2c);
//
//		gotoRowCol(prow, pcol);
//		cout << sym;
//	}
//}
//
//void DrawBox()
//{
//	char sym = -37;
//	double alpha = 0.001;
//	int left_top_corner[2] = { 0,10 };
//	int right_top_corner[2] = { 0,110 };
//	int left_bottom_corner[2] = { 32,10 };
//	int right_bottom_corner[2] = { 32,110 };
//
//	drawLine(left_top_corner[0], left_top_corner[1], right_top_corner[0], right_top_corner[1], alpha, sym);
//	drawLine(right_top_corner[0], right_top_corner[1], right_bottom_corner[0], right_bottom_corner[1], alpha, sym);
//	drawLine( right_bottom_corner[0], right_bottom_corner[1], left_bottom_corner[0], left_bottom_corner[1], alpha, sym);
//	drawLine(left_bottom_corner[0], left_bottom_corner[1], left_top_corner[0], left_top_corner[1], alpha, sym);
//
//	gotoRowCol(12, 114);
//	cout << "# Score=1";
//
//	gotoRowCol(14, 114);
//	cout << "* Score=5";
//
//
//}
//
//struct Position
//{
//	int row_i;
//	int col_i;
//};
//
//struct Snake
//{
//	Position* Pos;
//	int size;
//	char sym;
//	int score;
//	int direction;
//	char Left_Key, Right_Key, Up_Key, Down_Key;
//
//};
//
//bool valid_Food_Cordinates(Position& food_position, Snake& snake)
//{
//	for (int i = 0; i < snake.size; i++)
//	{
//		if (snake.Pos[i].row_i and snake.Pos[i].col_i == food_position.col_i)
//		{
//			return false;
//		}
//	}
//	return true;
//}
//
//void generate_Food(Position& food_position, Snake& snake, int rows, int cols, char& food_sym, int& food_score)
//{
//	do {
//		food_position.row_i = 1 + rand() % (rows - 2);
//		food_position.col_i = 11 + rand() % (cols - 11);
//	} while (valid_Food_Cordinates(food_position, snake) == false);
//
//	if (rand() % 10<3) 
//	{
//		food_sym = '*';
//		food_score = 5;
//	}
//	else {
//		food_sym = '#';
//		food_score = 1;
//	}
//}
//
//void init(Snake& snake, Position& food_position, char food_sym, int& Rows, int& Cols,int& food_score)
//{
//	Rows = 32;
//	Cols = 110;
//
//	snake.sym = 'O';
//	snake.size = 3;
//	snake.Pos = new Position[snake.size]{};
//
//	snake.Pos[0].row_i = Rows / 2;	snake.Pos[0].col_i = Cols / 2-1;
//	snake.Pos[1].row_i = Rows / 2;	snake.Pos[0].col_i = Cols / 2;
//	snake.Pos[2].row_i = Rows / 2;	snake.Pos[0].col_i = Cols / 2+1;
//
//
//	snake.direction = RIGHT;
//	snake.score = 0;
//	snake.Left_Key = 75;
//	snake.Right_Key = 77;
//	snake.Up_Key = 72;
//	snake.Down_Key = 80;
//
//	generate_Food(food_position, snake, Rows, Cols,food_sym,food_score);
//
//}
//
//void display_snake(Snake& snake)
//{
//	for (int i = 0; i < snake.size; i++)
//	{
//		gotoRowCol(snake.Pos[i].row_i, snake.Pos[i].col_i);
//		if (i == 0)
//		{
//			cout << '@';
//		}
//		else
//		{
//			cout << 'o';
//		}
//	}
//}
//
//void erase_snake(Snake& snake , char sym = ' ')
//{
//	for (int i = 0; i < snake.size; i++)
//	{
//		gotoRowCol(snake.Pos[i].row_i, snake.Pos[i].col_i);
//		cout << ' ';
//	}
//}
//
//void move_snake(Snake& snake, int rows, int cols)
//{
//	for (int i = snake.size - 1; i > 0; i--)
//	{
//		snake.Pos[i] = snake.Pos[i - 1];
//	}
//
//	switch (snake.direction)
//	{
//	case UP:
//		snake.Pos[0].row_i--;
//		if (snake.Pos[0].row_i <1)
//			snake.Pos[0].row_i = 31;
//		break;
//	case DOWN:
//		snake.Pos[0].row_i++;
//		if (snake.Pos[0].row_i >31)
//			snake.Pos[0].row_i = 1;
//		break;
//	case LEFT:
//		snake.Pos[0].col_i--;
//		if (snake.Pos[0].col_i <11)
//			snake.Pos[0].col_i = 109;
//		break;
//	case RIGHT:
//		snake.Pos[0].col_i++;
//		if (snake.Pos[0].col_i >109)
//			snake.Pos[0].col_i = 11;
//		break;
//	}
//}
//
//void change_Direction(Snake& snake, char key_pressed)
//{
//	int new_Direction = 0;
//	switch (key_pressed)
//	{
//	case 72:
//		new_Direction =UP;
//		break;
//	case 75:
//		new_Direction = LEFT;
//		break;
//	case 77:
//		new_Direction = RIGHT;
//		break;
//	case 80:
//		new_Direction = DOWN;
//		break;
//	}
//
//	snake.direction = new_Direction;
//}
//
//void display_Food(const Position & food_position, char food_sym)
//{
//	gotoRowCol(food_position.row_i, food_position.col_i);
//	cout << food_sym;
//}
//
//bool food_Eaten(Snake& snake, Position& food_position)
//{
//	return snake.Pos[0].row_i == food_position.row_i and snake.Pos[0].col_i == food_position.col_i;
//}
//
//void increase_Score_and_Snake(Snake& snake)
//{
//
//	Position* p_Pos = snake.Pos;
//
//	snake.size++;
//
//	snake.Pos = new Position[snake.size];
//
//	for (int i = 0; i < snake.size - 1; i++)
//		snake.Pos[i] = p_Pos[i];
//
//	snake.Pos[snake.size - 1] = p_Pos[snake.size - 2];
//
//}
//
//void display_Score(const Snake& snake)
//{
//	gotoRowCol(16, 114);  
//	cout << "Score: " << snake.score;
//}
//
//bool kill_Itself(const Snake& snake)
//{
//	for (int i = 1; i < snake.size; i++)
//	{
//		if (snake.Pos[0].row_i == snake.Pos[i].row_i &&
//			snake.Pos[0].col_i == snake.Pos[i].col_i)
//		{
//			return true;  
//		}
//	}
//	return false; 
//}
//
//void draw_GameOver()
//{
//	char sym = -37;
//	double alpha = 0.001;
//	int left_top_corner[2] = { 13,50 };
//	int right_top_corner[2] = { 13,72 };
//	int left_bottom_corner[2] = { 19,50 };
//	int right_bottom_corner[2] = { 19,72 };
//
//	drawLine(left_top_corner[0], left_top_corner[1], right_top_corner[0], right_top_corner[1], alpha, sym);
//	drawLine(right_top_corner[0], right_top_corner[1], right_bottom_corner[0], right_bottom_corner[1], alpha, sym);
//	drawLine(right_bottom_corner[0], right_bottom_corner[1], left_bottom_corner[0], left_bottom_corner[1], alpha, sym);
//	drawLine(left_bottom_corner[0], left_bottom_corner[1], left_top_corner[0], left_top_corner[1], alpha, sym);
//
//}
//
//int main()
//{
//	Snake snake;
//	Position food_position;
//	char food_sym = '#';
//	int food_score;
//
//	int rows;
//	int cols;
//		
//	hideConsoleCursor();
//	srand(time(NULL));
//	_getch();
//
//	DrawBox();
//	init(snake, food_position, food_sym, rows, cols, food_score);
//	display_snake(snake);
//	display_Food(food_position, food_sym);
//
//	while (true)
//	{
//		
//		if (_kbhit())
//		{
//			char key_pressed = _getch();
//			if (key_pressed == -32)
//			{
//				key_pressed = _getch();
//				change_Direction(snake, key_pressed);
//			}
//		}
//
//		erase_snake(snake);
//		move_snake(snake,rows,cols);
//		display_snake(snake);
//
//		if (food_Eaten(snake, food_position))
//		{
//			snake.score += food_score;
//			increase_Score_and_Snake(snake);
//			generate_Food(food_position, snake, rows, cols,food_sym,food_score);
//			display_Food(food_position, food_sym);
//		}
//
//		display_Score(snake);  
//
//		if (kill_Itself(snake))  
//		{
//			system("cls");
//			DrawBox();
//			draw_GameOver();
//			gotoRowCol(15, 53);
//			cout << "--- GAME OVER ---";
//			gotoRowCol(17, 55);
//			cout << "Total Score: " << snake.score;
//			break;  
//		}
//		Sleep(100);
//	}
//
//	_getch();
//
//	return 0;
//}
