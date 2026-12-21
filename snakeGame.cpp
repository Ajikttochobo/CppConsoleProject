# include <ncurses.h>
# include <string>
# include <vector>
# include <chrono>
# include <algorithm>

// TODO 이거 밑으로 가서 박으면 게임오버 아니고 Segmentation fault (core dumped) 뜨는거 해결하기
// TODO 진행방향 정반대방향으로 가는거 막기

int main()
{
    int mapSizeX = 20;
    int mapSizeY = 15;
    int maxSnakeLength = mapSizeX * mapSizeY;

    bool isWin = false;
    
    char direction = 'r';
    std::vector<std::vector<std::string>> map(mapSizeY, std::vector<std::string>(mapSizeX, "."));
    
    std::vector<std::pair<int, int>> snake = {{5, 8}, {4, 8}, {3, 8}, {2, 8}};
    std::pair<int, int> apple = {10, 8};

    auto lastMoveTime = std::chrono::steady_clock::now();

    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);
    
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
                if(direction == 'd') break;
                direction = 'u';
                break;
            case KEY_DOWN:
                if(direction == 'u') break;
                direction = 'd';
                break;
            case KEY_LEFT:
                if(direction == 'r') break;
                direction = 'l';
                break;
            case KEY_RIGHT:
                if(direction == 'l') break;
                direction = 'r' ;
                break;
        }
        
        auto currentTime = std::chrono::steady_clock::now();
        if(lastMoveTime + std::chrono::milliseconds(300) > currentTime)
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
        
        bool die = map[snake[0].second][snake[0].first] == "o" || snake[0].first < 0 || snake[0].first >= mapSizeX || snake[0].second < 0 || snake[0].second >= mapSizeY;

        if(snake[0] == apple)
        {
            apple = {rand() % mapSizeX, rand() % mapSizeY};
            while (map[apple.second][apple.first] != ".")
            {
                apple = {rand() % mapSizeX, rand() % mapSizeY};
            }
        }
        else if(!die)
        {
            snake.pop_back();
        }

        if(snake.size() > maxSnakeLength)
        {
            isWin = true;
        }

        if(die)
        {
            for (int i = 0; i < std::size(snake); i++)
            {
                map[std::clamp(snake[i].second, 0, mapSizeY - 1)][std::clamp(snake[i].first, 0, mapSizeX - 1)] = "x";
            }
            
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
            break;
        }

        map = std::vector<std::vector<std::string>>(mapSizeY, std::vector<std::string>(mapSizeX, "."));
        map[apple.second][apple.first] = "*";
        map[snake[0].second][snake[0].first] = "@";
        for (int i = 1; i < snake.size(); i++)
        {
            map[snake[i].second][snake[i].first] = "o";
        }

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

    isWin ? printw("You win!") : printw("Game over!");
    printw("\n");
    refresh();
}

// g++ snakeGame.cpp -o snakeGame -lncurses 