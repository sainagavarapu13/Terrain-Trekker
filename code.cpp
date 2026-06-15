#include <iostream>
#include <vector>
using namespace std;

int n, m;

vector<vector<char>> grid;
vector<vector<bool>> visited;
vector<pair<int,int>> path;

int dx[] = {-1, 1, 0, 0};
int dy[] = {0, 0, -1, 1};

bool dfs(int x, int y)
{
    if (x < 0 || x >= n || y < 0 || y >= m)
        return false;

    if (visited[x][y])
        return false;

    if (grid[x][y] == '#' || grid[x][y] == 'M')
        return false;

    visited[x][y] = true;
    path.push_back({x, y});

    if (grid[x][y] == 'G')
        return true;

    for (int k = 0; k < 4; k++)
    {
        int nx = x + dx[k];
        int ny = y + dy[k];

        if (dfs(nx, ny))
            return true;
    }

    // Backtrack if this path doesn't lead to goal
    path.pop_back();
    return false;
}

int main()
{
    cout << "Enter rows and cols: ";
    cin >> n >> m;

    grid.assign(n, vector<char>(m));
    visited.assign(n, vector<bool>(m, false));

    cout << "\nSymbols:\n";
    cout << "S = Start\n";
    cout << "G = Goal\n";
    cout << ". = Road\n";
    cout << "# = Tree\n";
    cout << "M = Mountain\n\n";

    int sx = -1, sy = -1;

    cout << "Enter maze:\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            cin >> grid[i][j];

            if (grid[i][j] == 'S')
            {
                sx = i;
                sy = j;
            }
        }
    }

    if (sx == -1)
    {
        cout << "\nStart position not found!\n";
        return 0;
    }

    bool found = dfs(sx, sy);

    if (!found)
    {
        cout << "\nNo path found!\n";
        return 0;
    }

    vector<vector<bool>> finalPath(n, vector<bool>(m, false));

    for (auto &p : path)
    {
        finalPath[p.first][p.second] = true;
    }

    cout << "\n=== DFS PATH FOUND ===\n\n";

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            if (grid[i][j] == 'S')
            {
                cout << "🧍 ";
            }
            else if (grid[i][j] == 'G')
            {
                cout << "🏰 ";
            }
            else if (grid[i][j] == '#')
            {
                cout << "🌲 ";
            }
            else if (grid[i][j] == 'M')
            {
                cout << "⛰️ ";
            }
            else if (finalPath[i][j])
            {
                cout << "🟨 ";
            }
            else
            {
                cout << "🛣️ ";
            }
        }
        cout << endl;
    }

    cout << "\nPath Length = " << path.size() - 1 << endl;

    return 0;
}


//Exampe path 
/* 
5 5
S . # . .
. . # . M
# . . . .
. M M M .
. . . G .
*/
