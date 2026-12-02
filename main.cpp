#include <iostream>
#include <string>
#include <vector>
#include <ncurses.h>

std::vector<std::vector<std::string>> map(3, std::vector<std::string>(3, "."));
int x = 1;
int y = 1;

int main() {
    
    initscr();
    noecho(); 
    cbreak();
    keypad(stdscr, TRUE); // 방향키를 KEY_UP 등으로 변환하도록 활성화
    
    /*
    std::string keyboardInput;

    while (true)
    {
        std::cin >> keyboardInput;
        
        if(keyboardInput == "a")
        {
            std::cout << "a 눌림" << std::endl;
        }
        else if(keyboardInput == "b")
        {
            std::cout << "b 눌림" << std::endl;
        }
    }
    */
    int keyboardInput;
    
    while (true)
    {
        clear();
        
        map[x][y] = "P";

        for(int i = 2; i >= 0; i--)
        {
            for(int j = 0; j <= 2; j++) // 가로세로 주의!!!!
            {
                printw("%s", map[j][i].c_str()); //std::cout은 ncurses에서 사용 안됨!
                // %s쓰는 이유는 행렬에 스트링 형태라는거 확인시켜서 주는거! (ncurss는 cpp 말고 c 기반이어서)
            }

            printw("\n"); // / 이거 말고 \ 이거써야함!!!
        }
        refresh();
        
        keyboardInput = getch(); // 아무 키나 누를 때까지 화면 유지

        map[x][y] = ".";

        if (keyboardInput == KEY_DOWN)
        {
            y = std::min(2, std::max(0, y - 1));
        }
        else if (keyboardInput == KEY_UP)
        {
            y = std::min(2, std::max(0, y + 1));
        }
        else if (keyboardInput == KEY_LEFT)
        {
            x = std::min(2, std::max(0, x - 1));
        }
        else if (keyboardInput == KEY_RIGHT)
        {
            x = std::min(2, std::max(0, x + 1)); //야 잠만 걍 switch문이 나으려나...
        }
    }
    
    endwin();
}
//g++ main.cpp -o app -lncurses