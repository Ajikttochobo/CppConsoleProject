# include <ncurses.h>
# include <string>
# include <vector>
# include <chrono>

int main()
{
    int mapSizeX = 20;
    int mapSizeY = 15;
    
    char direction = 'r';
    std::vector<std::vector<std::string>> map(mapSizeY, std::vector<std::string>(mapSizeX, "."));
    
    std::vector<std::pair<int, int>> snake = {{5, 8}, {4, 8}, {3, 8}, {2, 8}};
    std::pair<int, int> apple = {10, 8};

    auto lastMoveTime = std::chrono::steady_clock::now();

    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    
    map[apple.second][apple.first] = "*";
        map[snake[0].second][snake[0].first] = "@";
        for (int i = 1; i < snake.size(); i++)
        {
            map[snake[i].second][snake[i].first] = "o";
        }

    while (true)
    {
        switch (getch())
        {
            case KEY_UP:
                direction = 'u';
                break;
            case KEY_DOWN:
                direction = 'd';
                break;
            case KEY_LEFT:
                direction = 'l';
                break;
            case KEY_RIGHT:
                direction = 'r' ;
                break;
        }
        
        auto currentTime = std::chrono::steady_clock::now();
        if(lastMoveTime + std::chrono::milliseconds(500) > currentTime)
            continue;
        
        clear();

        switch (direction)
        {
            case 'u':
                snake.insert(snake.begin(), {snake[0].first, snake[0].second - 1});
                break;
            case 'd':
                snake.insert(snake.begin(), {snake[0].first, snake[0].second + 1});
                break;
            case 'l':
                snake.insert(snake.begin(), {snake[0].first - 1, snake[0].second});
                break;
            case 'r':
                snake.insert(snake.begin(), {snake[0].first + 1, snake[0].second});
                break;
        }

        snake.pop_back();
        map = std::vector<std::vector<std::string>>(mapSizeY, std::vector<std::string>(mapSizeX, "."));
        map[apple.second][apple.first] = "*";
        map[snake[0].second][snake[0].first] = "@";
        for (int i = 1; i < snake.size(); i++)
        {
            map[snake[i].second][snake[i].first] = "o";
        }
            //TODO 방향키 안먹는거 해결하기
        for (int y = 0; y < mapSizeY; y++)
        {
            for (int x = 0; x < mapSizeX; x++)
            {
                printw("%s", map[y][x].c_str());
                printw(" ");
            }
            printw("\n");
        }
        refresh();
        lastMoveTime = std::chrono::steady_clock::now();

        getch();
    }
}

// g++ snakeGame.cpp -o snakeGame -lncurses