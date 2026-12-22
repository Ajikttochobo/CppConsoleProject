# include <ncurses.h>
# include <algorithm>
# include <string>
# include <vector>
# include <chrono>
# include <utility>

void calculatePoint(std::vector<std::pair<std::pair<int, int>, int>> currentemptyGroups, 
    std::pair <std::string, int> prevGroup, 
    std::pair <std::string, int> currentGroup, 
    std::pair <std::string, int> nextGroup, 
    std::vector<std::vector<int>>& pointMap); // main 앞에서 미리 선언해줘야 main 안에서 쓸수 있음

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
            std::vector<std::vector<std::pair<std::pair<int, int>, std::string>>> arrayList;
            std::vector<std::pair<std::pair<int, int>, std::string>> array = {};
            std::vector<std::vector<int>> pointMap(15, std::vector<int>(15, 0));

            // 가로줄 전부
            for (int y = 0; y < 15; y++)
            {
                for (int x = 0; x < 15; x++)
                {
                    array.push_back({{x, y}, map[y][x]});
                }
                arrayList.push_back(array);
                array.clear();
            }
            
            //세로줄 전부
            for (int x = 0; x < 15; x++)
            {
                for (int y = 0; y < 15; y++)
                {
                    array.push_back({{x, y}, map[y][x]});
                }
                arrayList.push_back(array);
                array.clear();  
            }
            
            //우상향 대각선 전부
            for (int x = 0; x < 15; x++)
            {
                int coordX = x;
                int coordY = 14;
                
                while(coordX < 15 && coordY >= 0)
                {
                    array.push_back({{coordX, coordY}, map[coordY][coordX]});
                    coordX++;
                    coordY--;
                }
                arrayList.push_back(array);
                array.clear();
            }
            for (int y = 13; y >= 0; y--)
            {
              int coordX = 0;
              int coordY = y;
                
                while(coordX < 15 && coordY >= 0)
                {
                    array.push_back({{coordX, coordY}, map[coordY][coordX]});
                    coordX++;
                    coordY--;
                }
                arrayList.push_back(array);
                array.clear();  
            }
            //우하향 대각선 전부
            for (int x = 0; x < 15; x++)
            {
                int coordX = x;
                int coordY = 0;
                
                while(coordX < 15 && coordY < 15)
                {
                    array.push_back({{coordX, coordY}, map[coordY][coordX]});
                    coordX++;
                    coordY++;
                }
                arrayList.push_back(array);
                array.clear();
            }
            for (int y = 1; y < 15; y++)
            {
                int coordX = 0;
                int coordY = y;
                
                while(coordX < 15 && coordY < 15)
                {
                    array.push_back({{coordX, coordY}, map[coordY][coordX]});
                    coordX++;
                    coordY++;
                }
                arrayList.push_back(array);
                array.clear();  
            }
            
            std::pair <std::string, int> prevGroup = {"", 0};
            std::pair <std::string, int> currentGroup = {"Wall", 0};
            std::pair <std::string, int> nextGroup = {"", 0};

            std::vector<std::pair<std::pair<int, int>, int>> currentemptyGroups; // 이번 묶음이 . 으로 이루어져있을때, 즉 빈 공간이 있을때, 그 묶음의 길이를 저장 ((x, y), point)

            // 플레이어가 X, 컴퓨터가 O
            
            std::string nextSign = "";
            int nextGroupLength = 0;
            
            for(int i = 0; i < arrayList.size(); i++)
            {
                prevGroup = {"", 0};
                currentGroup = {"Wall", 0};
                nextGroup = {"", 0};
                nextSign = "";
                nextGroupLength = 0; // 한 어레이 분석 끝낼 때마다 변수 값 리셋
                
                for(int j = 0; j < arrayList[i].size(); j++)
                {
                    if(nextSign == "") // 이번 기호묶음 처음 보는거면 
                    {
                        nextSign = arrayList[i][j].second;
                        nextGroupLength++;
                    }
                    else if(arrayList[i][j].second == nextSign) // 이번 기호묶음이랑 다음 기호랑 같은거면
                    {
                        nextGroupLength++;
                    }
                    else //묶음 다 묶음
                    {
                        if(j == arrayList[i].size() - 1) //끝에 닿았을때
                        {
                            nextGroupLength++;
                            nextGroup = {nextSign, nextGroupLength};
                            nextSign = "";
                            nextGroupLength = 0;
                            // 한번 진행하고 한칸 뒤로 옮겨서 다시 진행
                            currentemptyGroups.clear();
                            for(int k = j - currentGroup.second + 1; k <= j; k++)
                            {
                                currentemptyGroups.push_back({arrayList[i][k].first, 0});
                            }
                            calculatePoint(currentemptyGroups, prevGroup, currentGroup, nextGroup, pointMap);
                            
                            prevGroup = currentGroup;
                            currentGroup = nextGroup;
                            nextGroup = {"Wall", 0};
                        }
                        else if(arrayList[i][j].second != nextSign) //단순 다음꺼랑 다른 기호일때
                        {
                            nextGroup = {nextSign, nextGroupLength};
                            nextSign = "";
                            nextGroupLength = 0;

                            j--;
                        }
                        

                        if((currentGroup.first == "X" || currentGroup.first == "O") && currentGroup.second >= 5)
                        {
                            //TODO 여기에 승리 처리 넣기
                        }
                        else if(currentGroup.first == ".")
                        {
                            currentemptyGroups.clear();
                            for(int k = j - currentGroup.second + 1; k <= j; k++)
                            {
                                currentemptyGroups.push_back({arrayList[i][k].first, 0});
                            }
                            calculatePoint(currentemptyGroups, prevGroup, currentGroup, nextGroup, pointMap);
                        }

                        prevGroup = currentGroup;
                        currentGroup = nextGroup;
                        nextGroup = {"", 0};
                    }
                }
            }

            //isPlayerTurn = true;

        }
    }    
}

void calculatePoint(std::vector<std::pair<std::pair<int, int>, int>> currentemptyGroups, 
    std::pair <std::string, int> prevGroup, 
    std::pair <std::string, int> currentGroup, 
    std::pair <std::string, int> nextGroup, 
    std::vector<std::vector<int>>& pointMap) // & 붙이는거는 원본을 수정할 수 있게 하는거
{
    //TODO 구현하기
    if(currentGroup.first != ".") return;
}

// g++ gomoku.cpp -o gomoku -lncurses