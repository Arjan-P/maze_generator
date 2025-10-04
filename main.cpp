#include <thread>
#include <chrono>
#include <string>
#include <cstring>
#include <iostream>
#include <vector>
#include <stack>

#include "cl_engine/engine.h"
#include "cl_engine/input.h"

using namespace std;

int mazeHeight;
int mazeWidth;
int *maze;

enum
{
	CELL_NORTH_PATH = 0x01,
	CELL_EAST_PATH = 0x02,
	CELL_SOUTH_PATH = 0x04,
	CELL_WEST_PATH = 0x08,
	CELL_VISITED = 0x10
};

int main()
{
	srand(static_cast<unsigned int>(time(0)));
	Screen screen;
	initInput();

	stack<pair<int, int>> stk;

	mazeWidth = screen.width() / 3;
	mazeHeight = screen.height() / 3;
	maze = new int[mazeWidth * mazeHeight];
	memset(maze, 0x00, mazeWidth * mazeHeight);

	int visitedCount = 0;

	stk.push(make_pair(0, 0));
	maze[0] = CELL_VISITED;
	visitedCount++;

	bool running = true;
	while(running)
	{
		this_thread::sleep_for(chrono::milliseconds(10));
		switch (getInput()) {
			case KEY_W:
				break;
			case KEY_S:
				break;
			case KEY_A:
				break;
			case KEY_D:
				break;
			case KEY_Q:       running = 0; break;
			default: break;
		}
		if(visitedCount < mazeHeight * mazeWidth)
		{
			vector<pair<int, int>> unvisitedNeighbors;
			vector<int> dir;

			int currX = stk.top().first;
			int currY = stk.top().second;

			if(currY > 0)
			{
				//check for northern
				if(!(maze[(currY - 1) * mazeWidth + currX] & CELL_VISITED))
				{
					unvisitedNeighbors.push_back(make_pair(currX, currY - 1));
					dir.push_back(CELL_NORTH_PATH);
				}
			}
			if(currX < mazeWidth - 1)
			{
				// check for eastern
				if(!(maze[currY * mazeWidth + currX + 1] & CELL_VISITED))
				{
					unvisitedNeighbors.push_back(make_pair(currX + 1, currY));
					dir.push_back(CELL_EAST_PATH);
				}
			}
			if(currY < mazeHeight - 1)
			{
				// check for southern
				if(!(maze[(currY + 1) * mazeWidth + currX]))
				{
					unvisitedNeighbors.push_back(make_pair(currX, currY + 1));
					dir.push_back(CELL_SOUTH_PATH);
				}
			}
			if(currX > 0)
			{
				// check for western
				if(!(maze[currY * mazeWidth + currX - 1]))
				{
					unvisitedNeighbors.push_back(make_pair(currX - 1, currY));
					dir.push_back(CELL_WEST_PATH);
				}
			}
			if(!unvisitedNeighbors.size())
			{
				// backtrack
				stk.pop();
			}
			else
			{
				int n = rand() % unvisitedNeighbors.size();
				pair<int, int> next = unvisitedNeighbors[n];
				int d = dir[n];
				maze[currY * mazeWidth + currX] |= d;
				auto rot4by2 = [](unsigned x) {
        				return ((x << 2) | (x >> 2)) & 0xF; // rotate by 2 within 4 bits
				};
				maze[next.second * mazeWidth + next.first] = CELL_VISITED;
				maze[next.second * mazeWidth + next.first] |= rot4by2(d);
				stk.push(next);
				visitedCount++;
			}

		}
		std::string c = screen.bgColor(0,0,0);
		screen.clear(c);
		for(int y = 0; y < screen.height() / 3; y++)
		{
			for(int x = 0; x < screen.width() / 3; x++)
			{
				int cell = maze[y * mazeWidth + x];

				std::string borderColor = screen.bgColor(0,0,0);
				std::string cellColor;
				if(x == stk.top().first && y == stk.top().second)
				{
					cellColor = screen.bgColor(100, 0, 0);
				}
				else
				{
					if(cell & CELL_VISITED)
					{
						cellColor = screen.bgColor(100, 100, 100);
					}
					else
					{
						cellColor = screen.bgColor(0, 0, 100);
					}
				}

				for(int cellY = 0; cellY < 2; cellY++)
				{
					for(int cellX = 0; cellX < 2; cellX++)
					{
						screen.draw(x * 3 + cellX, y * 3 + cellY, cellColor);
					}
				}
				
				if(cell & CELL_SOUTH_PATH)
					for(int borderX = 0; borderX < 2; borderX++)
						screen.draw(x * 3 + borderX, y * 3 + 2, cellColor);
				else
					for(int borderX = 0; borderX < 2; borderX++)
						screen.draw(x * 3 + borderX, y * 3 + 2, borderColor);

				if(cell & CELL_EAST_PATH)
					for(int borderY = 0; borderY < 2; borderY++)
						screen.draw(x * 3 + 2, y * 3 + borderY, cellColor);
				else
					for(int borderY = 0; borderY < 2; borderY++)
						screen.draw(x * 3 + 2, y * 3 + borderY, borderColor);
			}
		}
		screen.present();
	}
	return 0;
}
