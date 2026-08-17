#include<iostream>
#include<vector>
using namespace std;
void print_maze (vector<vector<char>> maze) {
    for (int i = 0; i < maze.size(); i++) {
        for (int j = 0; j < maze[i].size(); j++) {
            cout << maze[i][j] << " ";
        }
        cout << endl;
    }
}
struct player {
    string name;
    int steps;
};
int main()
{
  vector<player> players;
  while (true) {
      player p;
      cout << "\n Enter your name: ";
      cin >> p.name;
      p.steps = 0;
      //تكوين المتاهة 
      //P:player ,D:door ,E:exit , #:wall ,.:space ,T:trap ,K:key
      vector<vector<char>> maze = {
             {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', 'D', 'E'},
             {'#', '.', '.', '.', '#', '.', '.', '.', '.', '.', '.', '.', '.', '.', '#'},
             {'#', '.', '#', '.', '#', '.', '#', '#', '#', '#', '#', '.', '#', '#', '#'},
             {'#', '.', '#', '.', '.', '.', '.', '.', '.', '.', '#', '.', '.', '.', '#'},
             {'#', '#', '#', '#', '#', '.', '#', '#', '#', '.', '#', '#', '#', 'T', '#'},
             {'#', 'K', '.', '.', '#', '.', '#', '.', '.', '.', '.', '.', '#', '.', '#'},
             {'#', '#', '#', '.', '#', '.', '#', '.', '#', '#', '#', '.', '#', '.', '#'},
             {'#', '.', '.', '.', '.', '.', '#', 'T', '#', '.', '.', '.', '.', '.', '#'},
             {'#', '.', '#', '#', '#', '#', '#', '.', '#', '.', '#', '#', '#', '#', '#'},
             {'#', '.', '#', '.', '.', '.', '.', '.', '#', '.', '.', '.', '.', '.', '#'},
             {'#', '.', '#', '.', '#', '#', '#', '#', '#', '#', '#', '.', '#', '.', '#'},
             {'#', '.', '.', '.', '#', 'T', '.', '.', '.', '.', '.', '.', '#', '.', '#'},
             {'#', '#', '#', '.', '#', '.', '#', '#', '#', '#', '#', '.', '#', '.', '#'},
             {'P', '.', '.', '.', '.', '.', '#', '.', '.', '.', '.', '.', '.', '.', '#'},
             {'#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#', '#'}
      };
      print_maze(maze);
      //تحديد موقع اللاعب الحالي
      int row = 13, col = 0;
      //تحريك اللاعب 
      char step;
      int step_count = 0;
      bool key = false;
      while (true) {
          cout << endl;
          cin >> step;
          int new_row = row;
          int new_col = col;
          if (step == 'w')
              new_row--;
          else if (step == 's')
              new_row++;
          else if (step == 'a')
              new_col--;
          else if (step == 'd')
              new_col++;
          //عند الاصطدام بالحائط
          if (maze[new_row][new_col] == '#')
              cout << "Take care,Wall !!\n";
          //عند الخروج 
          else if (maze[new_row][new_col] == 'E') {
              p.steps = step_count;
              cout << "Congratulation🎆\n";
              if (step_count < 45)
                  cout << "⭐⭐⭐\n";
              else if (step_count >= 45 && step_count < 60)
                  cout << "⭐⭐\n";
              else
                  cout << "⭐\n";
              break;
          }
          //عند الوقوع في الفخ 
          else if (maze[new_row][new_col] == 'T') {
              cout << "You fell into the trap💣\n";
              maze[row][col] = '.';
              row = 13;
              col = 0;
              maze[row][col] = 'P';
              step_count++;
              cout << "Focus more and will come to the end\n";
          }
          else if (maze[new_row][new_col] == 'D' && !key)
              cout << "The door can not be opened without a key\n";
          else {
              //عند الحصول على المفتاح
              if (maze[new_row][new_col] == 'K') {
                  key = true;
                  cout << "Great,you took the key\n";
              }
              maze[row][col] = '.';
              row = new_row;
              col = new_col;
              maze[row][col] = 'P';
              step_count++;
          }
          print_maze(maze);
      }
      //عند تحسين مستوى اللاعب
      long long i;
      for (i = 0; i < players.size(); i++) {

          if (players[i].name == p.name) {
              if (p.steps < players[i].steps)
                  players[i].steps = p.steps;
              break;
          }
      }
      //لاعب جديد 
      if (i = players.size() || players.empty()) {
          players.push_back(p);
      }
      //ترتيب اللاعبين حسب مستوياتهم 
      if (players.size() > 1) {
          for (long long start = 0; start <= players.size() - 2; start++) {
              long long index = start;
              for (long long i = start + 1; i < players.size(); i++) {
                  if (players[i].steps < players[index].steps)
                      index = i;
              }
              swap(players[index], players[start]);
          }
      }
      cout << "🏆 Players List 🏆 \n";
      for (long long i = 0; i < players.size(); i++) {
          cout << i + 1 << ". " << players[i].name << " - " << players[i].steps << " steps\n";
      }
  }
    return 0;
}
