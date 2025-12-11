//============================================================================
// Name        : Tetris.cpp
// Author      : Sibt ul Hussain
// Version     :
// Copyright   : (c) Reserved
// Description : Basic 2D game of Tetris...
//============================================================================
#ifndef TETRIS_CPP_
#define TETRIS_CPP_
#include "util.h"
#include <iostream>
#include<vector>
#include<algorithm>
//#include<cstdlib>
#include<ctime>
#include<string>
//#include<sys/wait.h>
//#include<stdlib.h>
//#include<stdio.h>
#include<unistd.h>
#include<sstream>
#include<cmath>      // for basic math functions such as cos, sin, sqrt
#include <fstream>
using namespace std;

int fps = 5;
int shadow = 6;
int difficulty = 1;
const int bigSize = 1600;

#define FPS fps // frame per seconds

/* Function sets canvas size (drawing area) in pixels...
 *  that is what dimensions (x and y) your game will have
 *  Note that the bottom-left coordinate has value (0,0) and top-right coordinate has value (width-1,height-1)
 * */
void SetCanvasSize(int width, int height) {
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, width, 0, height, -1, 1); // set the screen size to given width and height.
    glMatrixMode( GL_MODELVIEW);
    glLoadIdentity();
}

/*
 * Main Canvas drawing function.
 * */

string gameState = "menu";
const int width = 1024, height = 800;
int background[width/16][height/16];
int drawMod[width/16][height/16];
bool backDrawn;
void DrawBackground()
{
	int top = height/16;
	if (gameState == "play")
		top = (height/16)-2;
	if (gameState == "play")
	{
		for (int i = 0; i < (width/16); i ++)
		{
			for (int j = (height/16); j >= top; j--)
			{
				DrawSquare(i*16, j*16-shadow, 17, colors[145]);
				DrawSquare(i*16, j*16, 17, colors[144]);
			}
		}
	}
	for (int i = 0; i < (width/16); i++)
	{
		for (int j = 0; j < top; j++)
		{
			if (!backDrawn)
			{
				int x = rand() % 3;
				if (x == 1)
				{
					//DrawSquare(16*i, 16*j, 16, colors[IVORY]); // IVORY SILVER
					background[i][j] =  141; // YELLOW_GREEN
				}
				else if (x == 0)
				{
					//DrawSquare(16*i, 16*j, 16, colors[SILVER]);
					background[i][j] = 142; // DARK_OLIVE_GREEN
					drawMod[i][j] = 1;
				}
				else
				{
					background[i][j] = 141; // custom color indexes used everywhere
				}
				
				if (gameState == "menu")
				{
					if (i > 25)
						background[i][j] = 141;
				}
				DrawSquare(i*16-drawMod[i][j], j*16-drawMod[i][j], 16+(2*drawMod[i][j]), colors[background[i][j]]);
			}
			else
			{
				DrawSquare(i*16-drawMod[i][j], j*16-drawMod[i][j], 16+(2*drawMod[i][j]), colors[background[i][j]]);
			}
		} 
	}
	backDrawn = true;
}

int movIncrement;
int direction;
int bodyRadius;
const int maxLength = (width/16) * ((height/16) - 2);
int snakeBody[3][maxLength][1];
bool snakeInit;

void InitSnake()
{
	if (!snakeInit)
	{
		for (int i = 0; i < maxLength; i++)
		{
			snakeBody[0][i][0] = -1;	
		}
		for (int i = 0; i < 3; i++)
			snakeBody[0][i][0] = 1;
		for (int i = 0; i < 3; i++)
			snakeBody[1][i][0] = 320 - 16*i;
		for (int i = 0; i < 3; i++)
			snakeBody[2][i][0] = 400;
	}
	snakeInit = true;
}

void BodySnake()
{
	int i = 0;
	int currLength = 0;
	do
	{
		currLength++;
		i++;
	} while (snakeBody[0][i][0] != -1);
	i = currLength - 1;
	//cout << currLength << endl;
	do
	{
		snakeBody[1][i][0] = snakeBody[1][i-1][0]; // next to before
		// Swapping the coordinates
		snakeBody[2][i][0] = snakeBody[2][i-1][0];
		i--;
	} while (i != 0);
}

void DrawSnake()
{
	int i = 0;
	do
	{
		if (i == 0)
		{
			DrawCircle(snakeBody[1][i][0] + 10, snakeBody[2][i][0] + 6, 10, colors[149]);
			DrawCircle(snakeBody[1][i][0] + 8, snakeBody[2][i][0] + 8, 10, colors[147]);
			if (direction != 3)
				DrawCircle(snakeBody[1][i][0] + 2, snakeBody[2][i][0] + 10, 2, colors[146]);
			if ((direction == 0) || (direction == 2))
			{
				int offset = -4;
				if (direction == 0)
					offset = 4;
				DrawCircle(snakeBody[1][i][0] + 8+offset, snakeBody[2][i][0] + 8+4, 2, colors[148]);
				DrawCircle(snakeBody[1][i][0] + 8+offset, snakeBody[2][i][0] + 8-4, 2, colors[148]);
			}
			else
			{
				int offset = 4;
				if (direction == 1)
					offset = -4;
				DrawCircle(snakeBody[1][i][0] + 8+4, snakeBody[2][i][0] + 8+offset, 2, colors[148]);
				DrawCircle(snakeBody[1][i][0] + 8-4, snakeBody[2][i][0] + 8+offset, 2, colors[148]);
			}
			DrawCircle(snakeBody[1][i][0] + 8, snakeBody[2][i][0] + 8, 4, colors[146]);
		}
		else
		{
			if (direction == 0)
				DrawSquare(snakeBody[1][i][0], snakeBody[2][i][0]-2, 16, colors[149]);
			else if (direction == 1)
				DrawSquare(snakeBody[1][i][0]+2, snakeBody[2][i][0], 16, colors[149]);
			else
				DrawSquare(snakeBody[1][i][0]+2, snakeBody[2][i][0]-2, 16, colors[149]);
			DrawSquare(snakeBody[1][i][0], snakeBody[2][i][0], 16, colors[147]);
			DrawSquare(snakeBody[1][i][0]+4, snakeBody[2][i][0]+4, 8, colors[146]);
			DrawSquare(snakeBody[1][i][0]+2, snakeBody[2][i][0]+10, 4, colors[146]);
		}
		//cout << snakeBody[1][i][0] << endl;
		i++;
	} while (snakeBody[0][i][0] != -1);
	//cout << endl;
}

void Direction()
{
	switch (direction)
    {
    case 0: // Right
    	snakeBody[1][0][0] += movIncrement;
    	break;
	case 1: // Down
		snakeBody[2][0][0] -= movIncrement;
		break;
	case 2: // Left
		snakeBody[1][0][0] -= movIncrement;
		break;
	case 3: // Up
		snakeBody[2][0][0] += movIncrement;
    }
    if (snakeBody[1][0][0] > width - 16)
    	{snakeBody[1][0][0] = 0;}
    if (snakeBody[2][0][0] > height - 16 - (16*2))
    	{snakeBody[2][0][0] = 0;}
	if (snakeBody[1][0][0] < 0)
		{snakeBody[1][0][0] = width - 16;} // out of bounds wrap
	if (snakeBody[2][0][0] < 0)
		{snakeBody[2][0][0] = height - 16 - (16*2);}
}

// Foood

int food[5][2];
int randSeeder;
int foodLife[5];
int foodLifeTime;
int SfoodLife;
int SfoodLifeTime;
int SfoodIndex;
bool foodDrawn;
int number[3] = {0};
int obstacleCoords[3][bigSize][2];

void DisplayFood() // Make super food not move
{
	if (gameState != "menu")
	{
		if (SfoodLife == SfoodLifeTime)
		{
			SfoodIndex = rand() % 5;
			SfoodLife = 0;
			foodLife[SfoodIndex] = 0;
			//cout << "SfoodIndex: " << SfoodIndex << endl;
		}
		else
		{
			SfoodLife++;
			//cout << SfoodLife << endl;
			if (SfoodLife == foodLifeTime)
				SfoodIndex = -1;
		}
		//cout << "here" << endl;
		for (int i = 0; i < 5; i++)
		{
			if (foodLife[i] == foodLifeTime)
				foodLife[i] = 0;
			if (foodLife[i] == 0)
			{
				foodLife[i]++;
				bool inValidSpawn;
				int iterateTo;
				if (foodDrawn)
					iterateTo = 5;
				else 
					iterateTo = i;
				do
				{
					inValidSpawn = false;
					food[i][0] = GetRandInRange(0, width/16)*16;
					randSeeder++;
					srand(time(0) + randSeeder);
					//cout << randSeeder << endl;
					food[i][1] = GetRandInRange(0, (height/16)-2)*16;
					
					if (!inValidSpawn)
					{
						for (int j = 0; j < iterateTo; j++) // Checking collision with other foods
						{
							if (j == i)
								continue;
							if ((food[i][0] == food[j][0]) && (food[i][1] == food[j][1]))
							{
								inValidSpawn = true;
								break;
							}
						}
						//cout << "Foods" << endl;
					}				
					if (!inValidSpawn)
					{
						for (int j = 0; j < iterateTo; j++) // Rows and columns
						{
							if (j == i)
								continue;
							if ((food[i][0] == food[j][0]) || (food[i][1] == food[j][1]))
							{
								inValidSpawn = true;
								break;
							}
						}
						//cout << "Columns" << endl;
					}
					if (!inValidSpawn)
					{
						for (int j = 0; j < iterateTo; j++) // Diagonals
						{
							if (j == i)
								continue;
							int referencePoint[5][2]; // 5
							referencePoint[j][0] = food[j][0]/16;
							referencePoint[j][1] = food[j][1]/16;
							for (int x = referencePoint[j][0], y = referencePoint[j][1]; (x < (width/16)) && (y < (height-2)/16); x++, y++)
							{
								if ((food[i][0]/16 == x) && (food[i][1]/16 == y))
									inValidSpawn = true;
							}
							for (int x = referencePoint[j][0], y = referencePoint[j][1]; x >= 0 && y >= 0; x--, y--)
							{
								if ((food[i][0]/16 == x) && (food[i][1]/16 == y))
									inValidSpawn = true;
							}
							if (inValidSpawn)
								break;
						}
						//cout << "Diagonals" << endl;
					}
					if (!inValidSpawn)
					{
						int currLength = 0;
						
						do
						{
							currLength++;
						} while (snakeBody[0][currLength][0] != -1);
						
						for (int j = 0; j < currLength; j++) // Checking collision with parts of snake
						{				
							if ((snakeBody[1][j][0] == food[i][0]) && (snakeBody[2][j][0] == food[i][1]))
							{
								inValidSpawn = true;
								break;
							}
						}
						//cout << "Snake" << endl;
					}
					if (!inValidSpawn)
					{
						for (int i = 0; i < difficulty; i++)
						{
							for (int p = 0; p < number[i]; p++)
							{
								if ((food[i][0]/16 == obstacleCoords[i][p][0]*16) && (food[i][1]/16 == obstacleCoords[i][p][1]*16))
								{
									//gameState = "gameOver";
									//played = false;
									//cout << "collided" << endl;
									//cout << obstacleCoords[i][p][0] << ' ' << obstacleCoords[i][p][1] << endl;
									//cout << food[i][0]/16 << ' ' << food[i][1]/16 << endl;
									inValidSpawn = true;
									break;
								}
							}
							if (inValidSpawn)
								break;
						}
					}
				} while (inValidSpawn);
			}
			else
				foodLife[i]++;
		}
	}
	
	for (int i = 0; i < 5; i++)
	{
		if (i == SfoodIndex && gameState != "menu")
		{
			DrawCircle(food[i][0] + 10, food[i][1] + 6, 8, colors[153]);
			DrawCircle(food[i][0] + 8, food[i][1] + 8, 8, colors[152]);
			DrawCircle(food[i][0] + 8-16, food[i][1] + 8-4, 1, colors[152]);
			DrawCircle(food[i][0] + 8+4, food[i][1] + 8+16, 3, colors[152]);
			DrawCircle(food[i][0] + 8-16+4, food[i][1] + 8-16, 2, colors[152]);
			DrawCircle(food[i][0] + 8+16, food[i][1] + 8+4, 1, colors[152]);
		}
		else if (gameState != "menu")
		{
			DrawCircle((food[i][0]) + 10, (food[i][1]) + 6, 8, colors[154]);
			DrawCircle((food[i][0]) + 8, (food[i][1]) + 8, 8, colors[151]);
		}
		if (gameState == "menu")
		{
			DrawCircle(16*30 + 10, 16*20 + 6, 8, colors[153]);
			DrawCircle(16*30 + 8, 16*20 + 8, 8, colors[152]);
			DrawCircle(16*30 + 8-16, 16*20 + 8-4, 1, colors[152]);
			DrawCircle(16*30 + 8+4, 16*20 + 8+16, 3, colors[152]);
			DrawCircle(16*30 + 8-16+4, 16*20 + 8-16, 2, colors[152]);
			DrawCircle(16*30 + 8+16, 16*20 + 8+4, 1, colors[152]);
			DrawCircle(16*40 + 10, 16*30 + 6, 8, colors[154]);
			DrawCircle(16*40 + 8, 16*30 + 8, 8, colors[151]);
			DrawCircle(16*29 + 10, 16*10 + 6, 8, colors[154]);
			DrawCircle(16*29 + 8, 16*10 + 8, 8, colors[151]); // dummy foods
			DrawCircle(16*38 + 10, 16*15 + 6, 8, colors[154]);
			DrawCircle(16*38 + 8, 16*15 + 8, 8, colors[151]);
		}
	}
	foodDrawn = true;
}

int scoreCounter;
string score;

void DisplayScore()
{
	score = "";
	int finScore = scoreCounter;
	while (finScore != 0)
	{
		int remainder = finScore % 10;
		finScore /= 10;
		score = static_cast<char>(remainder+48) + score;
	}
	if (scoreCounter == 0)
		score = "Your score is: 0";
	else
		score = "Your score is: " + score;
	DrawString(40, height-28, score, colors[WHITE]);
}

bool played = false;
int globalBottomLeft[3][2];
int globalTopRight[3][2]; // Used in Obstacles function
string scores[3];

void GameHistory()
{
    ifstream readFile;
    string scoreCounter1 = to_string(scoreCounter);
    readFile.open("scores.txt");

    if (readFile.is_open()) 
    {
        for (int line = 0; line < 3; line++) 
        {
            getline(readFile, scores[line]);
        }
        readFile.close();

        scores[0] = scores[1];
        scores[1] = scores[2];
        scores[2] = scoreCounter1;
               
        ofstream writeFile;
        writeFile.open("scores.txt");

        if (writeFile.is_open()) 
        {
            for (int i = 0; i < 3; i++) 
            {
                writeFile << scores[i] << "\n"; 
            }
            writeFile.close();
        }
    }
}

void Collision()
{
	int j = 0;
	do
	{
		j++;
	} while (snakeBody[0][j][0] != -1);
	//cout << j << endl;
	for (int k = 1; k < j; k++)
	{	
		if ((snakeBody[1][k][0] == snakeBody[1][0][0]) && (snakeBody[2][k][0] == snakeBody[2][0][0]))
		{
			gameState = "gameOver";
			played = false;
		}
		//cout << snakeBody[1][k][0] << ' ' << snakeBody[1][0][0] << ' ' << snakeBody[2][k][0] << ' ' << snakeBody[2][0][0] << endl;
	}
	for (int i = 0; i < difficulty; i++)
	{
		for (int p = 0; p < number[i]; p++)
		{
			if ((snakeBody[1][0][0] == obstacleCoords[i][p][0]*16) && (snakeBody[2][0][0] == obstacleCoords[i][p][1]*16))
			{
				gameState = "gameOver";
				played = false;
				//cout << "collided" << endl;
				//cout << obstacleCoords[i][p][0] << ' ' << obstacleCoords[i][p][1] << endl;
				//cout << snakeBody[1][0][0]/16 << ' ' << snakeBody[2][0][0]/16 << endl;
			}
		}
	}
	for (int i = 0; i < 5; i++)
	{
		if ((snakeBody[1][0][0] == food[i][0]) && (snakeBody[2][0][0] == food[i][1]))
		{
			foodLife[i] = foodLifeTime;
			snakeBody[0][j][0] = 1;
			GameHistory();
			if (i == SfoodIndex)
			{
				scoreCounter += 20;
				foodLife[i] = 0;
				SfoodIndex = -1;
			}
			else
				scoreCounter += 5;
			//cout << "Length: " << j << endl;
		}	
	}
}

int menuPointer[6];
int pointingTo;
bool menuVarsInit = false;
int menuSnakeBody[3][3][1];

void MenuSnake()
{
	for (int i = 0; i < 3; i++)
		menuSnakeBody[0][i][0] = 1;
	for (int i = 0; i < 3; i++)
		menuSnakeBody[1][i][0] = 16*30 - 16*i;
	for (int i = 0; i < 3; i++)
		menuSnakeBody[2][i][0] = 22*16;
}

void InitMenuVariables()
{
	if (!menuVarsInit)
	{
		for (int i = 0; i < 6; i++)
		{
			menuPointer[i] = i;
		}
		pointingTo = 0;
		MenuSnake();
	}
	menuVarsInit = true;
}

void Menu()
{
	DrawRoundRect(50+shadow, height-150-shadow, 245, 115, colors[145], 20);
	DrawRoundRect(50, height-150, 245, 115, colors[144], 20);
	DrawString(100, height-100, "SNEK GAME", colors[WHITE]);
	DrawRoundRect(60+shadow, 100-shadow, 245, 400, colors[145], 20);
	DrawRoundRect(60, 100, 245, 400, colors[144], 20);
	DrawRoundRect(100, height-366, 150, 50, colors[145], 20);
	DrawString(140, height-350, "Menu", colors[WHITE]);
	DrawString(100, height-400, "Start Game", colors[WHITE]);
	DrawString(100, height-450, "Resume Game", colors[WHITE]);
	DrawString(100, height-500, "Change Level", colors[WHITE]);
	DrawString(100, height-550, "High Scores", colors[WHITE]);
	DrawString(100, height-600, "Game History", colors[WHITE]);
	DrawString(100, height-650, "Exit", colors[WHITE]);
	DrawString(500, height-40, "Press Enter to continue, esc to exit/go back", colors[WHITE]);
	DrawString(500, height-70, "Use arrow keys for navigation, Press \'P\' to pause", colors[WHITE]);
	DrawRoundRect(280, height-(400+(pointingTo*50)), 20, 20, colors[145], 5);
	DrawLine(90, height-(375+(pointingTo*50))-30, 90, height-(375+(pointingTo*50)), 5, colors[145]);
	//DrawLine(24*16+shadow, 16*5-shadow, 24*16+shadow, 16*5+544-shadow, 16*2, colors[145]);
	DrawLine(24*16+shadow, 16*5-shadow, 24*16+shadow, 6*5+544/2-shadow+16, 16*2, colors[145]);
	DrawLine(24*16+shadow, 16*5+544/2-32+64+16-shadow, 24*16+shadow, 16*5+544-shadow, 16*2, colors[145]);
	//DrawLine(width-16*6+shadow, 16*5-shadow, width-16*6+shadow, 16*5+544-shadow, 16*2, colors[145]);
	DrawLine(width-16*6+shadow, 16*5-shadow, width-16*6+shadow, 6*5+544/2-shadow+16, 16*2, colors[145]);
	DrawLine(width-16*6+shadow, 16*5+544/2-32+64+16-shadow, width-16*6+shadow, 16*5+544-shadow, 16*2, colors[145]);
	DrawLine(24*16+shadow, 16*5-shadow, width-16*6+shadow, 16*5-shadow, 16*2, colors[145]);
	DrawLine(24*16+shadow, 16*5+544-shadow, width-16*6+shadow, 16*5+544-shadow, 16*2, colors[145]);
	//DrawLine(24*16, 16*5, 24*16, 16*5+544, 16*2, colors[144]);
	DrawLine(24*16, 16*5, 24*16, 16*5+544/2-32, 16*2, colors[144]);
	DrawLine(24*16, 16*5+544/2-32+64+16, 24*16, 16*5+544, 16*2, colors[144]);
	//DrawLine(width-16*6, 16*5, width-16*6, 16*5+544, 16*2, colors[144]);
	DrawLine(width-16*6, 16*5, width-16*6, 16*5+544/2-32, 16*2, colors[144]);
	DrawLine(width-16*6, 16*5+544/2-32+64+16, width-16*6, 16*5+544, 16*2, colors[144]);
	DrawLine(24*16, 16*5, width-16*6, 16*5, 16*2, colors[144]);
	DrawLine(24*16, 16*5+544, width-16*6, 16*5+544, 16*2, colors[144]);
}

void GameOverCalc(string &strHighScore)
{
	int highscore = 0;
	ifstream readFile;
	string firstHalf = "The highscore is: ";
	// Create object to read 
	readFile.open("highscore.txt");
	
	if (readFile.is_open())
	{
		readFile >> highscore;
	}
	
	readFile.close();
	
	ofstream writeFile("highscore.txt");
	// Make sure file is open
	
	if (writeFile.is_open())
	{
		if (scoreCounter > highscore)
		{
			highscore = scoreCounter; 
			firstHalf = "You beat the previous high score: "; // Displaying custom message
		}
	}
	writeFile << highscore; // Write to file, replacing content 
	
	writeFile.close();
	
	while (highscore != 0)
	{
		int remainder = highscore % 10;
		highscore /= 10;
		strHighScore = char(remainder+48) + strHighScore; // Shifting the proper ASCII values
	}
	
	strHighScore = firstHalf + strHighScore;
}

void GameOver()
{
	DrawRoundRect(50, height-350, 600, 310, colors[145], 20);
	DrawString(100, height-100, "Game Over!", colors[RED]);
	DrawString(100, height-250, score, colors[RED]);
	string strHighScore = "";
	
	GameOverCalc(strHighScore);
	DrawString(100, height-300, strHighScore, colors[RED]);
}

int obstacles[3][5]; // 0 - x1 / 1 - y1 / 2 - x2 / 3 - y2 / 4 - lwidth
int obstaclesLife[3];
int obstaclesLifeTime;
int obstacleType[3];
int globalObstacleCorners[3][4];
bool obstaclesGenerated;

bool ObstacleSpawn(int bottomLeft[], int topRight[], int offset)
{
	bool inValidObstacle = false;
	//cout << bottomLeft[0] << ' ' << bottomLeft[1] << ' ' << topRight[0]  << ' ' << topRight[1] << endl;
	for (int x = bottomLeft[0]-offset; x < topRight[0]+offset; x++)
	{
		for (int y = bottomLeft[1]-offset; y < topRight[1]+offset; y++)
		{
			for (int f = 0; f < 5; f++)
			{
				if (((x == food[f][0]) && (y == food[f][1])) || ((x == (food[f][0] + 1)) && (y == (food[f][1] - 1))))
					inValidObstacle = true;
			}
			int currLength = 0;
			do
			{
				currLength++;
			} while (snakeBody[0][currLength][0] != -1);
			for (int s = 0; s < currLength; s++)
			{
				if ((((snakeBody[1][s][0]/16) == x) && ((snakeBody[2][s][0]/16) == y)) || (((snakeBody[1][s][0]/16) + 1 == x) && ((snakeBody[2][s][0]/16) - 1) == y))
					inValidObstacle = true; 
			}
		}
		if (inValidObstacle)
			break;
	}
	return inValidObstacle;
}

bool ObstacleSpawnTwo(int iterateTo, int i)
{
	bool inValidObstacle = false;
	//cout << "here1" << endl;
	for (int j = 0; j < iterateTo; j++)
	{
		if (j == i)
			continue;
		//cout << "here2" << endl;
		for (int x = globalObstacleCorners[i][0]-5; x <= globalObstacleCorners[i][2]+5; x++)
		{
			//cout << "here3" << endl;
			for (int y = globalObstacleCorners[i][1]-5; y <= globalObstacleCorners[i][3]+5; y++)
			{
				//cout << x << ' ' << y << endl;
				if (((globalObstacleCorners[j][0] == x) && (globalObstacleCorners[j][1] == y)) || ((globalObstacleCorners[j][2] == x) && (globalObstacleCorners[j][3] == y)))
					inValidObstacle = true;
				if (((globalObstacleCorners[j][0] == x) && (globalObstacleCorners[j][3] == y)) || ((globalObstacleCorners[j][2] == x) && (globalObstacleCorners[j][1] == y)))
					inValidObstacle = true;
				if ((globalObstacleCorners[j][0] < globalObstacleCorners[i][0]) && (globalObstacleCorners[j][2] > globalObstacleCorners[i][0]) && (globalObstacleCorners[j][1] < globalObstacleCorners[i][1]) && (globalObstacleCorners[j][3] > globalObstacleCorners[i][1]))
					inValidObstacle = true;
				if ((globalObstacleCorners[j][0] < globalObstacleCorners[i][2]) && (globalObstacleCorners[j][2] > globalObstacleCorners[i][2]) && (globalObstacleCorners[j][1] < globalObstacleCorners[i][1]) && (globalObstacleCorners[j][3] > globalObstacleCorners[i][1]))
					inValidObstacle = true;
				if ((globalObstacleCorners[j][0] < globalObstacleCorners[i][0]) && (globalObstacleCorners[j][2] > globalObstacleCorners[i][0]) && (globalObstacleCorners[j][1] < globalObstacleCorners[i][3]) && (globalObstacleCorners[j][3] > globalObstacleCorners[i][3]))
					inValidObstacle = true;
				if ((globalObstacleCorners[j][0] < globalObstacleCorners[i][2]) && (globalObstacleCorners[j][2] > globalObstacleCorners[i][2]) && (globalObstacleCorners[j][1] < globalObstacleCorners[i][3]) && (globalObstacleCorners[j][3] > globalObstacleCorners[i][3]))
					inValidObstacle = true;
			}
			if (inValidObstacle)
				break;
		}
		if (inValidObstacle)
			break;
	}
		
	return inValidObstacle;
}

void Obstacles()
{
	for (int i = 0; i < difficulty; i++)
	{
		int iterateTo;
		if (obstaclesGenerated)
			iterateTo = difficulty;
		else
			iterateTo = i;
		//iterateTo = 3;
		if (obstaclesLife[i] == obstaclesLifeTime)
			obstaclesLife[i] = 0;
		for (int i = 0; i < difficulty; i++)
		{
			if (obstaclesLife[i] == 0)
			{
				//obstaclesLife[i]++;
				for (int j = 0; j < bigSize; j++)
				{
					for (int z = 0; z < 2; z++)
					{
						obstacleCoords[i][j][z] = -1;
					}
				}
				//cout << "Reset" << endl;
			}
		}
		if (obstaclesLife[i] == 0)
		{
			randSeeder++;
			srand(time(0) + randSeeder);
			obstacleType[i] = rand() % 5; // 0 to 4
			obstaclesLife[i]++;
			bool inValidObstacle;
			do
			{
				inValidObstacle = false;
				switch (obstacleType[i])
				{
				case 0: // Vertical Line
				{
					number[i] = 0;
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][0] = GetRandInRange(5, (width/16)-5);
					obstacles[i][2] = obstacles[i][0];
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][1] = GetRandInRange(5, (height/16)-12);
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][3] = GetRandInRange(10, (height/16)-2);
					int randomNo = rand() % 3;
					switch (randomNo)
					{
					case 0:
						obstacles[i][4] = 2;
						break;
					case 1:
						obstacles[i][4] = 4;
						break;
					case 2:
						obstacles[i][4] = 6;
						break;
					}
					//obstacles[i][4] = GetRandInRange(2, 4);
					if (!inValidObstacle)
					{
						if ((obstacles[i][3]-obstacles[i][1] < 0) || (obstacles[i][3]-obstacles[i][1] < 10) || (obstacles[i][3]-obstacles[i][1] > 25))
							inValidObstacle = true;
					}
					if (!inValidObstacle)
					{
						
						int bottomLeft[2];
						globalBottomLeft[i][0] = bottomLeft[0] = obstacles[i][0];
						globalBottomLeft[i][1] = bottomLeft[1] = obstacles[i][1];
						int topRight[2];
						globalTopRight[i][0] = topRight[0] = obstacles[i][2];
						globalTopRight[i][1] = topRight[1] = obstacles[i][3];
						
						inValidObstacle = ObstacleSpawn(bottomLeft, topRight, obstacles[i][4]);
						globalObstacleCorners[i][0] = bottomLeft[0] - (obstacles[i][4]/2);
						globalObstacleCorners[i][1] = bottomLeft[1];
						globalObstacleCorners[i][2] = topRight[0] + (obstacles[i][4]/2);
						globalObstacleCorners[i][3] = topRight[1]-1;
					}
					
					//int number = 0;
					for (int x = (globalBottomLeft[i][0] - obstacles[i][4]/2); x < (globalTopRight[i][0] + obstacles[i][4]/2); x++)
					{
						for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					
					//number[i] = 0;
					
					//cout << "Obstacle: " << inValidObstacle << endl;
					if (!inValidObstacle)
					{
						inValidObstacle = ObstacleSpawnTwo(iterateTo, i);
					}
					break;
				}
				case 1: // Horizontal Line
				{
					//obstacles[i][4] = GetRandInRange(2, 4);
					number[i] = 0;
					randSeeder++;
					srand(time(0) + randSeeder);
					int randomNo = rand() % 3;
					switch (randomNo)
					{
					case 0:
						obstacles[i][4] = 2;
						break;
					case 1:
						obstacles[i][4] = 4;
						break;
					case 2:
						obstacles[i][4] = 6;
						break;
					}
					obstacles[i][1] = GetRandInRange(5, (height/16)-(4+(obstacles[i][4])/2));
					obstacles[i][3] = obstacles[i][1];
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][0] = GetRandInRange(5, (width/16)-12);
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][2] = GetRandInRange(5, (width/16)-2);
					if (!inValidObstacle)
					{
						if ((obstacles[i][2]-obstacles[i][0] < 0) || (obstacles[i][2]-obstacles[i][0] < 10) || (obstacles[i][2]-obstacles[i][0] > 45))
							inValidObstacle = true;
					}
					if (!inValidObstacle)
					{
						int bottomLeft[2];
						globalBottomLeft[i][0] = bottomLeft[0] = obstacles[i][0];
						globalBottomLeft[i][1] = bottomLeft[1] = obstacles[i][1];
						int topRight[2];
						globalTopRight[i][0] = topRight[0] = obstacles[i][2];
						globalTopRight[i][1] = topRight[1] = obstacles[i][3];
						
						inValidObstacle = ObstacleSpawn(bottomLeft, topRight, obstacles[i][4]);
						
						globalObstacleCorners[i][0] = bottomLeft[0];
						globalObstacleCorners[i][1] = bottomLeft[1] - (obstacles[i][4]/2);
						globalObstacleCorners[i][2] = topRight[0];
						globalObstacleCorners[i][3] = topRight[1] + (obstacles[i][4]/2);
					}
					//cout << "Obstacle: " << inValidObstacle << endl;
					//int number = 0;
					for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
					{
						for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalTopRight[i][1] + obstacles[i][4]/2); y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					if (!inValidObstacle)
					{
						inValidObstacle = ObstacleSpawnTwo(iterateTo, i);
					}
					break;
				}
				case 2: // U
				{
					/*obstacles[i][0] = 64/16; // x axis value
 					obstacles[i][1] = 640/16; // y axis 
					obstacles[i][2] = 320/16; // y axis
					obstacles[i][3] = obstacles[i][1] - obstacles[i][2]; // x axis
					obstacles[i][4] = 1*3; // width*/
					number[i] = 0;
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][0] = GetRandInRange(5, (width/16)-5);
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][1] = GetRandInRange(5, (height/16)-4);
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][2] = GetRandInRange(5, (height/16)-4-6);
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][3] = obstacles[i][0]+(obstacles[i][1] - obstacles[i][2]);
					int randomNo = rand() % 2;
					switch (randomNo)
					{
					case 0:
						obstacles[i][4] = 2;
						break;
					case 1:
						obstacles[i][4] = 4;
						break;
					}
					if (!inValidObstacle)
					{
						if ((obstacles[i][3]-obstacles[i][0] < 6) || (obstacles[i][3]-obstacles[i][0] > 25) || (obstacles[i][3] > ((width/16)-5)))
							inValidObstacle = true;
					}
					if (!inValidObstacle)
					{
						int bottomLeft[2];
						globalBottomLeft[i][0] = bottomLeft[0] = obstacles[i][0];
						globalBottomLeft[i][1] = bottomLeft[1] = obstacles[i][2];
						int topRight[2];
						globalTopRight[i][0] = topRight[0] = obstacles[i][3];
						globalTopRight[i][1] = topRight[1] = obstacles[i][1];
						
						inValidObstacle = ObstacleSpawn(bottomLeft, topRight, obstacles[i][4]);
						globalObstacleCorners[i][0] = bottomLeft[0] - obstacles[i][4]/2;
						globalObstacleCorners[i][1] = bottomLeft[1] - obstacles[i][4]/2;
						globalObstacleCorners[i][2] = topRight[0] + obstacles[i][4]/2;
						globalObstacleCorners[i][3] = topRight[1];
					}
					//cout << "Obstacle: " << inValidObstacle << endl;
					//int number = 0;
					for (int x = (globalBottomLeft[i][0] - obstacles[i][4]/2); x < (globalBottomLeft[i][0] + obstacles[i][4]/2); x++)
					{
						for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
					{
						for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalBottomLeft[i][1] + obstacles[i][4]/2); y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					for (int x = (globalTopRight[i][0] - obstacles[i][4]/2); x < (globalTopRight[i][0] + obstacles[i][4]/2); x++)
					{
						for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					if (!inValidObstacle)
					{
						inValidObstacle = ObstacleSpawnTwo(iterateTo, i);
					}
					break;
					/*obstacles[i][0] = 64/16; // x axis value
 					obstacles[i][1] = 640/16; // y axis 
					obstacles[i][2] = 320/16; // y axis
					obstacles[i][3] = obstacles[i][1] - obstacles[i][2]; // x axis
					obstacles[i][4] = 1*3; // width*/
				}
				case 3: // L
				{
					/*obstacles[i][0] = 320/16; // x axis
					obstacles[i][1] = 640/16; // y axis
					obstacles[i][2] = 320/16; // y axis
					obstacles[i][3] = (obstacles[i][1] + obstacles[i][2]) / 2; // x axis
					obstacles[i][4] = 1*3; // width*/
					number[i] = 0;
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][0] = GetRandInRange(5, (width/16)-5);
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][2] = GetRandInRange(5, (height/16)-14);
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][1] = GetRandInRange(5, (height/16)-4);
					obstacles[i][3] = obstacles[i][0]+((obstacles[i][1] - obstacles[i][2])/2);
					obstacles[i][4] = GetRandInRange(2, 4);
					randSeeder++;
					srand(time(0) + randSeeder);
					int randomNo = rand() % 2;
					switch (randomNo)
					{
					case 0:
						obstacles[i][4] = 2;
						break;
					case 1:
						obstacles[i][4] = 4;
						break;
					}
					if (!inValidObstacle)
					{
						if (((obstacles[i][1] - obstacles[i][2]) < 5) || ((obstacles[i][1] - obstacles[i][2]) > 15) || ((obstacles[i][3] - obstacles[i][0]) < 5) || (obstacles[i][3] > ((width/16)-5)))
							inValidObstacle = true;
					}
					if (!inValidObstacle)
					{
						int bottomLeft[2];
						globalBottomLeft[i][0] = bottomLeft[0] = obstacles[i][0];
						globalBottomLeft[i][1] = bottomLeft[1] = obstacles[i][2];
						int topRight[2];
						globalTopRight[i][0] = topRight[0] = obstacles[i][3];
						globalTopRight[i][1] = topRight[1] = obstacles[i][1];
						
						inValidObstacle = ObstacleSpawn(bottomLeft, topRight, obstacles[i][4]);
						globalObstacleCorners[i][0] = bottomLeft[0] - obstacles[i][4]/2;
						globalObstacleCorners[i][1] = bottomLeft[1] - obstacles[i][4]/2;
						globalObstacleCorners[i][2] = topRight[0] + obstacles[i][4]/2;
						globalObstacleCorners[i][3] = topRight[1];
					}
					//int number = 0;
					for (int x = (globalBottomLeft[i][0] - obstacles[i][4]/2); x < (globalBottomLeft[i][0] + obstacles[i][4]/2); x++)
					{
						for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
					{
						for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalBottomLeft[i][1] + obstacles[i][4]/2); y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					//cout << "Obstacle: " << inValidObstacle << endl;
					if (!inValidObstacle)
					{
						inValidObstacle = ObstacleSpawnTwo(iterateTo, i);
					}
					break;
					/*obstacles[i][0] = 320/16; // x axis
					obstacles[i][1] = 640/16; // y axis
					obstacles[i][2] = 320/16; // y axis
					obstacles[i][3] = (obstacles[i][1] + obstacles[i][2]) / 2; // x axis
					obstacles[i][4] = 1*3; // width*/
				}
				case 4: // Z
				{
					/*for (int z = 0; z < 20; z++)
					{
						for (int c = 0; c < 2; c++)
						{
							DrawSquare(16*5+(z*16), 16*30+(c*16), 16, colors[RED]);
							if (z != 0 || z != 19) 
								DrawSquare(16*5+(z*16), 16*30+(c*16), 17, colors[YELLOW]);
						}
					}
					for (int z = 0; z < 20; z++)
					{
						for (int c = 0; c < 2; c++)
						{
							DrawSquare(16*5+(20*16)-(z*16+16), 16*30-(z*16), 16, colors[BLUE]);
							if (z != 19)
								DrawSquare(16*5+(20*16)-(z*16+16+16), 16*30-(z*16), 16, colors[BLUE]);
							if (z < 18)
								DrawSquare(16*5+(20*16)-(z*16+16+16+16), 16*30-(z*16), 16, colors[BLUE]);
						}
					}
					for (int z = 0; z < 20; z++)
					{
						for (int c = 0; c < 2; c++)
						{
							DrawSquare(16*5+(z*16), 16*30-(19*16)+(c*16), 16, colors[RED]);
						}
					}
					DrawLine(500, 600, 700, 600, 50, colors[GREEN]);
					DrawLine(700, 600, 500, 200, 50, colors[RED]);
					DrawLine(500, 200, 700, 200, 50, colors[BLUE]);*/
					/*DrawLine(31*16, 37*16, 43*16, 37*16, 16*2, colors[GREEN]);
					DrawLine(43*16, 37*16, 31*16, 25*16, 16*2, colors[RED]);
					DrawLine(31*16, 25*16, 43*16, 25*16, 16*2, colors[BLUE]);*/
					//obstacles[i][4] = GetRandInRange(2, 4);
					number[i] = 0;
					obstacles[i][4] = 2;
					obstacles[i][0] = GetRandInRange(5, (width/16));
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][2] = GetRandInRange(5, (width/16));
					randSeeder++;
					srand(time(0) + randSeeder);
					obstacles[i][1] = GetRandInRange(5, (height/16)-4);
					obstacles[i][3] = obstacles[i][1]-(obstacles[i][2] - obstacles[i][0]);
					
					if (!inValidObstacle)
					{
						if (((obstacles[i][2] - obstacles[i][0]) < 5) || ((obstacles[i][2] - obstacles[i][0]) > 25) || (obstacles[i][3] < 5) || (obstacles[i][3] > obstacles[i][1]))
							inValidObstacle = true;
						/*if ((obstacles[i][2] - obstacles[i][0]) != (obstacles[i][1] - obstacles[i][3]))
							inValidObstacle = true;*/
					}
					if (!inValidObstacle)
					{
						int bottomLeft[2];
						globalBottomLeft[i][0] = bottomLeft[0] = obstacles[i][0];
						globalBottomLeft[i][1] = bottomLeft[1] = obstacles[i][3];
						int topRight[2];
						globalTopRight[i][0] = topRight[0] = obstacles[i][2];
						globalTopRight[i][1] = topRight[1] = obstacles[i][1];
						
						inValidObstacle = ObstacleSpawn(bottomLeft, topRight, obstacles[i][4]);
						globalObstacleCorners[i][0] = bottomLeft[0] - obstacles[i][4]/2;
						globalObstacleCorners[i][1] = bottomLeft[1] - obstacles[i][4]/2;
						globalObstacleCorners[i][2] = topRight[0] + obstacles[i][4]/2;
						globalObstacleCorners[i][3] = topRight[1] + obstacles[i][4]/2;
					}
					// 31 37 43 25 16*2
					//int number = 0;
					for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
					{
						for (int y = (globalTopRight[i][1] - obstacles[i][4]/2); y < (globalTopRight[i][1] + obstacles[i][4]/2); y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					for (int x = globalBottomLeft[i][0], y = (globalBottomLeft[i][1] + obstacles[i][4]/2); ((x < globalTopRight[i][0]) && (y < globalTopRight[i][1] - obstacles[i][4]/2)); x++, y++)
					{
						obstacleCoords[i][number[i]][0] = x;
						obstacleCoords[i][number[i]][1] = y;
						number[i]++;
						obstacleCoords[i][number[i]][0] = x+1;
						obstacleCoords[i][number[i]][1] = y;
						number[i]++;
						obstacleCoords[i][number[i]][0] = x+2;
						obstacleCoords[i][number[i]][1] = y;
						number[i]++;
					}
					for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
					{
						for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalBottomLeft[i][1] + obstacles[i][4]/2); y++)
						{
							obstacleCoords[i][number[i]][0] = x;
							obstacleCoords[i][number[i]][1] = y;
							number[i]++;
						}
					}
					//cout << "Obstacle: " << inValidObstacle << endl;
					if (!inValidObstacle)
					{
						inValidObstacle = ObstacleSpawnTwo(iterateTo, i);
						cout << i << endl;
					}
					break;
				}
				}
			} while (inValidObstacle);
		}
		else
		{
			obstaclesLife[i]++;
		}
	}
	for (int i = 0; i < difficulty; i++)
	{
		number[i] = 0;
		if ((obstacleType[i] == 0) || (obstacleType[i] == 1))
		{
			DrawLine(obstacles[i][0]*16+shadow, obstacles[i][1]*16-shadow, obstacles[i][2]*16+shadow, obstacles[i][3]*16-shadow, obstacles[i][4]*16, colors[145]);
			DrawLine(obstacles[i][0]*16, obstacles[i][1]*16, obstacles[i][2]*16, obstacles[i][3]*16, obstacles[i][4]*16, colors[144]);
			//DrawSquare(globalObstacleCorners[i][0]*16+10, globalObstacleCorners[i][3]*16-10, 16, colors[150]);
			//int number = 0;
			
			if (obstacleType[i] == 0)
			{
				for (int x = (globalBottomLeft[i][0] - obstacles[i][4]/2); x < (globalTopRight[i][0] + obstacles[i][4]/2); x++)
				{
					for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
					{
						//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
						number[i]++;
					}
				}
			}
			else
			{
				for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
				{
					//cout << "here" << endl;
					for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalTopRight[i][1] + obstacles[i][4]/2); y++)
					{
						//cout << "here2" << endl;
						//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
						number[i]++;
					}
				}
			}
		}
		else if (obstacleType[i] == 2)
		{
			DrawLine(obstacles[i][0]*16+shadow, obstacles[i][1]*16-shadow, obstacles[i][0]*16+shadow, obstacles[i][2]*16-shadow, obstacles[i][4]*16, colors[145]);
			DrawLine(obstacles[i][0]*16, obstacles[i][1]*16, obstacles[i][0]*16, obstacles[i][2]*16, obstacles[i][4]*16, colors[144]);
			DrawLine(obstacles[i][0]*16+shadow, obstacles[i][2]*16-shadow, obstacles[i][3]*16+shadow, obstacles[i][2]*16-shadow, obstacles[i][4]*16, colors[145]);
			DrawLine(obstacles[i][3]*16+shadow, obstacles[i][2]*16-shadow, obstacles[i][3]*16+shadow, obstacles[i][1]*16-shadow, obstacles[i][4]*16, colors[145]);
			DrawLine(obstacles[i][0]*16, obstacles[i][2]*16, obstacles[i][3]*16, obstacles[i][2]*16, obstacles[i][4]*16, colors[144]);
			DrawLine(obstacles[i][3]*16, obstacles[i][2]*16, obstacles[i][3]*16, obstacles[i][1]*16, obstacles[i][4]*16, colors[144]);
			//int number = 0;
			for (int x = (globalBottomLeft[i][0] - obstacles[i][4]/2); x < (globalBottomLeft[i][0] + obstacles[i][4]/2); x++)
			{
				for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
				{
					//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
					number[i]++;
				}
			}
			for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
			{
				for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalBottomLeft[i][1] + obstacles[i][4]/2); y++)
				{
					//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
					number[i]++;
				}
			}
			for (int x = (globalTopRight[i][0] - obstacles[i][4]/2); x < (globalTopRight[i][0] + obstacles[i][4]/2); x++)
			{
				for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
				{
					//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
					number[i]++;
				}
			}
		}
		else if (obstacleType[i] == 3)
		{
			DrawLine(obstacles[i][0]*16+shadow, obstacles[i][1]*16-shadow, obstacles[i][0]*16+shadow, obstacles[i][2]*16-shadow, obstacles[i][4]*16, colors[145]);
			DrawLine(obstacles[i][0]*16, obstacles[i][1]*16, obstacles[i][0]*16, obstacles[i][2]*16, obstacles[i][4]*16, colors[144]);
			DrawLine(obstacles[i][0]*16+shadow, obstacles[i][2]*16-shadow, obstacles[i][3]*16+shadow, obstacles[i][2]*16-shadow, obstacles[i][4]*16, colors[145]);
			DrawLine(obstacles[i][0]*16, obstacles[i][2]*16, obstacles[i][3]*16, obstacles[i][2]*16, obstacles[i][4]*16, colors[144]);
			//int number = 0;
			for (int x = (globalBottomLeft[i][0] - obstacles[i][4]/2); x < (globalBottomLeft[i][0] + obstacles[i][4]/2); x++)
			{
				for (int y = globalBottomLeft[i][1]; y < globalTopRight[i][1]; y++)
				{
					//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
					number[i]++;
				}
			}
			//cout << "HELLO" << endl;
			for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
			{
				for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalBottomLeft[i][1] + obstacles[i][4]/2); y++)
				{
					//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
					number[i]++;
				}
			}
		}
		/*for (int z = 0; z < 20; z++)
		{
			for (int c = 0; c < 2; c++)
			{
				DrawSquare(16*5+(z*16), 16*30+(c*16), 16, colors[RED]);
			}
		}
		for (int z = 0; z < 20; z++)
		{
			for (int c = 0; c < 2; c++)
			{
				DrawSquare(16*5+(20*16)-(z*16+16), 16*30-(z*16), 16, colors[BLUE]);
				if (z != 19)
					DrawSquare(16*5+(20*16)-(z*16+16+16), 16*30-(z*16), 16, colors[BLUE]);
				if (z < 18)
					DrawSquare(16*5+(20*16)-(z*16+16+16+16), 16*30-(z*16), 16, colors[BLUE]);
			}
		}
		for (int z = 0; z < 20; z++)
		{
			for (int c = 0; c < 2; c++)
			{
				DrawSquare(16*5+(z*16), 16*30-(19*16)+(c*16), 16, colors[RED]);
			}
		}
		if (SfoodLife%2)
		{*/
		else if (obstacleType[i] == 4)
		{
			DrawLine(obstacles[i][0]*16+shadow, obstacles[i][1]*16-shadow, obstacles[i][2]*16+shadow, obstacles[i][1]*16-shadow, 16*2, colors[145]);
			DrawLine(obstacles[i][0]*16, obstacles[i][1]*16, obstacles[i][2]*16, obstacles[i][1]*16, 16*2, colors[144]);
			DrawLine(obstacles[i][2]*16+shadow, obstacles[i][1]*16-shadow, obstacles[i][0]*16+shadow, obstacles[i][3]*16-shadow, 16*2, colors[145]);
			DrawLine(obstacles[i][2]*16, obstacles[i][1]*16, obstacles[i][0]*16, obstacles[i][3]*16, 16*2, colors[144]);
			DrawLine(obstacles[i][0]*16+shadow, obstacles[i][3]*16-shadow, obstacles[i][2]*16+shadow, obstacles[i][3]*16-shadow, 16*2, colors[145]);
			DrawLine(obstacles[i][0]*16, obstacles[i][3]*16, obstacles[i][2]*16, obstacles[i][3]*16, 16*2, colors[144]);
			//int number = 0;
			for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
			{
				for (int y = (globalTopRight[i][1] - obstacles[i][4]/2); y < (globalTopRight[i][1] + obstacles[i][4]/2); y++)
				{
					//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
					number[i]++;
				}
			}
			for (int x = globalBottomLeft[i][0], y = (globalBottomLeft[i][1] + obstacles[i][4]/2); ((x < globalTopRight[i][0]) && (y < globalTopRight[i][1] - obstacles[i][4]/2)); x++, y++)
			{
				//DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
				number[i]++;
				//DrawSquare(obstacleCoords[i][number[i]][0]*16+1, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
				number[i]++;
				//DrawSquare(obstacleCoords[i][number[i]][0]*16+2, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
				number[i]++;
			}
			for (int x = globalBottomLeft[i][0]; x < globalTopRight[i][0]; x++)
			{
				for (int y = (globalBottomLeft[i][1] - obstacles[i][4]/2); y < (globalBottomLeft[i][1] + obstacles[i][4]/2); y++)
				{
				//	DrawSquare(obstacleCoords[i][number[i]][0]*16, obstacleCoords[i][number[i]][1]*16, 16, colors[RED]);
					number[i]++;
				}
			}
		}

		//DrawLine(100, 200, 100, 500, 50, colors[RED]);
		//cout << obstacles[i][0] << ' ' << obstacles[i][1] << ' ' << obstacles[i][2] << ' ' << obstacles[i][3] << ' ' << obstacles[i][4] << endl;
	}
	obstaclesGenerated = true;
	if (randSeeder > 10000000)
		randSeeder = 0;
}

bool gameVarsInit = false;

void InitGameplayVariables()
{
	if (!gameVarsInit)
	{
		backDrawn = false;
		movIncrement = 16;
		direction = 0;
		bodyRadius = 16;
		snakeInit = false;
		randSeeder = 0;
		foodLifeTime = fps * 15;
		SfoodLifeTime = fps * 60;
		SfoodIndex = -1;
		SfoodLife = 0;
		scoreCounter = 0;
		foodDrawn = false;
		//difficulty;
		obstaclesLifeTime = fps * 30;
		obstaclesGenerated = false;
		shadow = 6;

		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 5; j++)
			{
				obstacles[i][j] = 0;
			}
		}
		for (int i = 0; i < 3; i++)
		{
			obstaclesLife[i] = fps * 30;
			obstacleType[i] = -1;
			number[i] = 0;
		}
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 4; j++)
			{
				globalObstacleCorners[i][j] = -1;
			}
		}
		for (int i = 0; i < 5; i++)
		{
			foodLife[i] = 0;
		}
		for (int i = 0; i < (width/16); i++)
		{
			for (int j = 0; j < (height/16); j++)
			{
				drawMod[i][j] = 0;
			}
		}
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < bigSize; j++)
			{
				for (int z = 0; z < 2; z++)
				{
					obstacleCoords[i][j][z] = -1;
				}
			}
		}
		for (int i = 0; i < 3; i++)
		{
			for (int j = 0; j < 2; j++)
			{
				globalBottomLeft[i][j] = 0;
				globalTopRight[i][j] = 0;
			}
		}
	}
	gameVarsInit = true;
}

void MenuSnakeMove()
{
	for (int i = 0; i < 3; i++)
	{
		menuSnakeBody[1][i][0] += 16;
		if (menuSnakeBody[1][i][0] > (width-16*7))
			menuSnakeBody[1][i][0] = 16*25;
	}
}

void MenuSnakeDisplay()
{
	int direction = 2;
	for (int i = 0; i < 3; i++)
	{
		if (i == 0)
		{
			DrawCircle(menuSnakeBody[1][i][0] + 10, menuSnakeBody[2][i][0] + 6, 10, colors[149]);
			DrawCircle(menuSnakeBody[1][i][0] + 8, menuSnakeBody[2][i][0] + 8, 10, colors[147]);
			if (direction != 3)
				DrawCircle(menuSnakeBody[1][i][0] + 2, menuSnakeBody[2][i][0] + 10, 2, colors[146]);
			if ((direction == 0) || (direction == 2))
			{
				int offset = -4;
				if (direction == 0)
					offset = 4;
				DrawCircle(menuSnakeBody[1][i][0] + 8+offset, menuSnakeBody[2][i][0] + 8+4, 2, colors[148]);
				DrawCircle(menuSnakeBody[1][i][0] + 8+offset, menuSnakeBody[2][i][0] + 8-4, 2, colors[148]);
			}
			else
			{
				int offset = 4;
				if (direction == 1)
					offset = -4;
				DrawCircle(menuSnakeBody[1][i][0] + 8+4, menuSnakeBody[2][i][0] + 8+offset, 2, colors[148]);
				DrawCircle(menuSnakeBody[1][i][0] + 8-4, menuSnakeBody[2][i][0] + 8+offset, 2, colors[148]);
			}
			DrawCircle(menuSnakeBody[1][i][0] + 8, menuSnakeBody[2][i][0] + 8, 4, colors[146]);
		}
		else
		{
			if (direction == 0)
				DrawSquare(menuSnakeBody[1][i][0], menuSnakeBody[2][i][0]-2, 16, colors[149]);
			else if (direction == 1)
				DrawSquare(menuSnakeBody[1][i][0]+2, menuSnakeBody[2][i][0], 16, colors[149]);
			else
				DrawSquare(menuSnakeBody[1][i][0]+2, menuSnakeBody[2][i][0]-2, 16, colors[149]);
			DrawSquare(menuSnakeBody[1][i][0], menuSnakeBody[2][i][0], 16, colors[147]);
			DrawSquare(menuSnakeBody[1][i][0]+4, menuSnakeBody[2][i][0]+4, 8, colors[146]);
			DrawSquare(menuSnakeBody[1][i][0]+2, menuSnakeBody[2][i][0]+10, 4, colors[146]);
		}
		//cout << snakeBody[1][i][0] << endl;
	}
}

int difficultyPointer = 0;

void Difficulty()
{
	DrawRoundRect(525+8+shadow, 150-shadow, 245, 200, colors[145], 20);
	DrawRoundRect(525+8, 150, 245, 200, colors[144], 20);
	DrawString(620, 290, "Easy", colors[WHITE]);
	DrawString(620, 240, "Hard", colors[WHITE]);
	DrawString(620, 190, "Insane", colors[WHITE]);
	DrawRoundRect(690, 288-(difficultyPointer*50), 20, 20, colors[145], 5);
	DrawLine(610, 290-(difficultyPointer*50)-30+25, 610, 290-(difficultyPointer*50)+25, 5, colors[145]);
}

void HighScore()
{
	int highscore;
	ifstream readFile;
	string message = "";

	readFile.open("highscore.txt");
	
	if (readFile.is_open())
	{
		readFile >> highscore;
	}
	
	readFile.close();
	
	while (highscore != 0)
	{
		int remainder = highscore % 10;
		highscore /= 10;
		message = static_cast<char>(48+remainder) + message;
	}
	
	message = "The current highscore is: " + message;
	DrawRoundRect(480+8+shadow, 360-shadow, 340, 200, colors[145], 20);
	DrawRoundRect(480+8, 360, 340, 200, colors[144], 20);
	
	DrawString(500, 460, message, colors[WHITE]);
	
}

void ShowHistory()
{
	DrawRoundRect(525+8+shadow, 150-shadow, 245, 200, colors[145], 20);
	DrawRoundRect(525+8, 150, 245, 200, colors[144], 20);
	DrawString(620, 290, scores[0], colors[WHITE]);
	DrawString(620, 240, scores[1], colors[WHITE]);
	DrawString(620, 190, scores[2], colors[WHITE]);
}

void Display(){
    // set the background color using function glClearColotgr.
    // to change the background play with the red, green and blue values below.
    // Note that r, g and b valuesw must be in the range [0,1] where 0 means dim rid and 1 means pure red and so on.

    glClearColor(0/*Red Component*/, 0.0/*Green Component*/,
            0.0/*Blue Component*/, 0 /*Alpha component*/);// Red==Green==Blue==1 --> White Colour
    glClear(GL_COLOR_BUFFER_BIT);   //Update the colors
    
    if (gameState == "play")
    {
    	played = true;
		InitGameplayVariables();
		//cout << 1 << endl;
		DrawSquare(0, 0, 800-(16*2), colors[143]);
		DrawSquare(600, 0, 800-(16*2), colors[143]);
		DrawSquare(1000, 0, 800-(16*2), colors[143]);
		DrawBackground();
		//cout << 2 << endl;
		InitSnake();
		
		//cout << 3 << endl;
		BodySnake();
		//cout << 4 << endl;
		Direction();
		//cout << 5 << endl;
		DisplayFood();
		//cout << 6 << endl;
		DrawSnake();
		//cout << 7 << endl;
		Obstacles();
		//cout << 8 << endl;
		Collision();
		//cout << 9 << endl;
		DisplayScore();
		//cout << 10 << endl;
   	}
   	//cout << played << endl;
   	if (gameState == "menu" ||  gameState == "difficulty" || gameState == "highscore" || gameState == "history")
   	{
   		DrawSquare(24*16, 16*5, 560, colors[143]);
   		DrawBackground();
   		GameHistory();
   		InitMenuVariables();
   		Menu();
   		if (gameState != "difficulty")
   		{
   			MenuSnakeMove();
   		}
		MenuSnakeDisplay();
		if (gameState == "difficulty")
		{
			Difficulty();
		}
		if (gameState == "highscore")
		{
			HighScore();			
		}
		if (gameState == "history")
		{
			ShowHistory();
		}
		DisplayFood();
		DrawString(580, 30, "Play a game before you try to change levels", colors[WHITE]);
   		gameVarsInit = false;
   		//cout << pointingTo << endl;
   	}
   	
   	if (gameState == "gameOver")
   	{
   		DrawBackground();
   		//InitGameOverVariables();
   		GameOver();
   		menuVarsInit = false;
   	}
   	
   	if (gameState == "confirmation")
   	{
   		DrawBackground();
   		DrawRoundRect(50, height-300, 600, 260, colors[145], 20);
   		DrawString(100, height-100, "Are you sure you want to continue?", colors[RED]);
   		DrawString(100, height-150, "There is already a game that could resume.", colors[RED]);
   		DrawString(100, height-200, "Press Enter to continue", colors[RED]);
   		DrawString(100, height-250, "Or press esc to go back", colors[RED]);
   	}
    
    //DrawSquare( startx , starty , bodyRadius,colors[BROWN]); //This will draw a square shape of size 100x100  at x=300 and y=300
    //DrawSquare( startx + 10, starty + 10, bodyRadius - 20, colors[SADDLE_BROWN]);
    //DrawString( 50, 600, "Here are some are basic shapes", colors[MISTY_ROSE]); // this will print given string at x=50 , y=600
    //DrawString( 50, 570, "You will use these to make your game", colors[MISTY_ROSE]); // this will print given string at x=50 , y=570
    //DrawCircle( 200 , 200 , 50 , colors[5]); // This will draw a circle at x=200,y=200 of radius 50
    								
																		//                    v1( x,y )   v2( x,y )  , v3( x,y ) 
    //DrawTriangle( 300, 50 , 500, 50 , 400 , 250, colors[MISTY_ROSE] );  // Trianlge Vertices v1(300,50) , v2(500,50) , v3(400,250)
    
    //DrawLine(int x1, int y1, int x2, int y2, int lwidth, float *color)
    //DrawLine( 550 , 50 ,  550 , 600 , 20 , colors[MISTY_ROSE] );
     
 	  glutSwapBuffers(); // do not modify this line..
}

/*This function is called (automatically) whenever any non-printable key (such as up-arrow, down-arraw)
 * is pressed from the keyboard
 *
 * You will have to add the necessary code here when the arrow keys are pressed or any other key is pressed...
 *
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 *
 * */

void NonPrintableKeys(int key, int x, int y) {
    if (key == GLUT_KEY_LEFT   /*GLUT_KEY_LEFT is constant and contains ASCII for left arrow key*/) {
		//startx -= mov;	
		if (direction != 0)								// what to do when left key is pressed...
			direction = 2;
		
      
    } else if (key == GLUT_KEY_RIGHT  /*GLUT_KEY_RIGHT is constant and contains ASCII for right arrow key*/) {
		//startx += mov;	
		if (direction != 2)
			direction = 0;
    } else if (key == GLUT_KEY_UP) /*GLUT_KEY_UP is constant and contains ASCII for up arrow key*/ {
        //starty += mov;	
        if (direction != 1)
       		direction = 3;
       	if (gameState == "menu")
       	{
			pointingTo--;
			if (pointingTo == -1)
				pointingTo = 5;
		}
		if (gameState == "difficulty")
		{
			difficultyPointer--;
			if (difficultyPointer == -1)
				difficultyPointer = 2;
		}
    }
    else if (key == GLUT_KEY_DOWN)   /*GLUT_KEY_DOWN is constant and contains ASCII for down arrow key*/ {
		//starty -= mov;
		if (direction != 3)	
			direction = 1;
		if (gameState == "menu")
		{
			pointingTo++;
			if (pointingTo == 6)
				pointingTo = 0;
		}
		if (gameState == "difficulty")
		{
			difficultyPointer++;
			if (difficultyPointer == 3)
				difficultyPointer = 0;
		}
    }
    

    /* This function calls the Display function to redo the drawing. Whenever you need to redraw just call
     * this function*/
     glutPostRedisplay();

}

/*This function is called (automatically) whenever any printable key (such as x,b, enter, etc.)
 * is pressed from the keyboard
 * This function has three argument variable key contains the ASCII of the key pressed, while x and y tells the
 * program coordinates of mouse pointer when key was pressed.
 * */
void PrintableKeys(unsigned char key, int x, int y) {
    if (key == KEY_ESC/* Escape key ASCII*/) {
    	if (gameState == "play")
    		gameState = "menu";
    	else if (gameState == "difficulty")
    		gameState = "menu";
    	else if (gameState == "confirmation" || gameState == "gameOver" || gameState == "highscore" || gameState == "history")
    		gameState = "menu";
    	else if (gameState == "menu")
        	exit(1); // exit the program when escape key is pressed.
    }
    if (key == 'R' || key=='r'/* Escape key ASCII*/) {
        //exit(1); // exit the program when escape key is pressed.
    	//aswangle+=90;
    }
    if (key == 'P' || key == 'p')
    {
    	gameState = "menu";
    }
    
    else if (int(key) == 13)
    {  
    	if (gameState == "menu")
    	{
			switch (pointingTo)
			{
			case 0:
				if (played)
				{
					gameState = "confirmation";
					//cout << "it worked" << endl;
				}
				else
				{
					gameState = "play";
				}
				break;
			case 1:
				if (played)
				{
					gameVarsInit = true;
					gameState = "play";
				}
				break;
			case 2:
				if (played)
					gameState = "difficulty";
				break;
			case 3:
				gameState = "highscore";
				break;
			case 4:
				gameState = "history";
				break;
			case 5:
				exit(1);
				break;
			}
		}
		else if (gameState == "gameOver")
		{
			gameState = "menu";
		}
		else if (gameState == "confirmation")
		{
			gameState = "play";
		}
		else if (gameState == "difficulty")
		{
			switch (difficultyPointer)
			{
			case 0:
				fps = 5;
				difficulty = 1;
				break;
			case 1:
				fps = 15;
				difficulty = 2;
				break;
			case 2:
				fps = 30;
				difficulty = 3;
				break;
			}
		}
		
	}
    
    glutPostRedisplay();
}

/*
 * This function is called after every 1000.0/FPS milliseconds
 * (FPS is defined on in the beginning).
 * You can use this function to animate objects and control the
 * speed of different moving objects by varying the constant FPS.
 *
 * */

void Timer(int m) {

// implement your functionality here
	glutPostRedisplay();
// once again we tell the library to call our Timer function after next 1000/FPS
    glutTimerFunc(1000.0 / FPS, Timer, 0);
}

/*
 * our gateway main function
 * */
int main(int argc, char*argv[]) {
    //int width = 1080, height = 800; // i have set my window size to be 800 x 600
    InitRandomizer(); // seed the random number generator...
    glutInit(&argc, argv); // initialize the graphics library...

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA); // we will be using color display mode
    glutInitWindowPosition(50, 50); // set the initial position of our window
    glutInitWindowSize(width, height); // set the size of our window
    glutCreateWindow("Snake game"); // set the title of our game window
    SetCanvasSize(width, height); // set the number of pixels...

// Register your functions to the library,
// you are telling the library names of function to call for different tasks.
//glutDisplayFunc(display); // tell library which function to call for drawing Canvas.
    glutDisplayFunc(Display); // tell library which function to call for drawing Canvas.
    glutSpecialFunc(NonPrintableKeys); // tell library which function to call for non-printable ASCII characters
    glutKeyboardFunc(PrintableKeys); // tell library which function to call for printable ASCII characters
// This function tells the library to call our Timer function after 1000.0/FPS milliseconds...
    glutTimerFunc(5.0 / FPS, Timer, 0);

// now handle the control to library and it will call our registered functions when
// it deems necessary...
    glutMainLoop();
    return 1;
}
#endif /* Snake Game */

