# include <ncurses.h>
# include <algorithm>
# include <string>
# include <vector>
# include <chrono>


int main()
{
    std::vector<std::vector<std::string>> map(15, std::vector<std::string>(15, "."));
    std::pair<int, int> player = {7, 7};
    bool isPlayerTurn = true;

    auto lastBlinkTime = std::chrono::steady_clock::now();
    bool isBlinkOn = true;

    initscr();
    noecho();
    cbreak();
    nodelay(stdscr, TRUE);
    keypad(stdscr, TRUE);

    while (true)
    { 
        if(isPlayerTurn)
        { 
            auto currentTime = std::chrono::steady_clock::now();
            auto input = getch();
            if(lastBlinkTime + std::chrono::milliseconds(400) < currentTime)
            {
                isBlinkOn = !isBlinkOn;
                lastBlinkTime = currentTime;
            }
            else if(input == ERR)
            {
                continue;
            }
            if((input == '\n' || input == '\r' || input == KEY_ENTER) && map[player.second][player.first] == ".")
            {
                map[player.second][player.first] = "X";
                isPlayerTurn = false;         
            }
            
            switch (input)
            {
                case KEY_UP:
                    player.second = std::clamp(player.second - 1, 0, 14);
                    break;
                case KEY_DOWN:
                    player.second = std::clamp(player.second + 1, 0, 14);
                    break;
                case KEY_LEFT:
                    player.first = std::clamp(player.first - 1, 0, 14);
                    break;
                case KEY_RIGHT:
                    player.first = std::clamp(player.first + 1, 0, 14);
                    break;
            }
            clear();
            for (int y = 0; y < 15; y++)
            {
                for (int x = 0; x < 15; x++)
                {
                    if(player.first == x && player.second == y)
                    {
                        printw(isBlinkOn || !isPlayerTurn ? "X " : "  ");
                    }
                    else
                    {
                        printw("%s ", map[y][x].c_str());
                    }
                }
                printw("\n");
            }
            refresh();
            
        }
        else
        {
            //여기에 컴퓨터 로직
        }
    }    
}

// g++ gomoku.cpp -o gomoku -lncurses 