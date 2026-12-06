#include <bits/stdc++.h>
using namespace std;

int check(vector<vector<int>>& grid, int x, int y) {
    if(x<0 || y<0 || x >= grid[0].size() || y >= grid.size()) return -1;
    return grid[y][x];
}

void fill(int& cur, int& x, int& y, int& dec, int d, int s, unordered_map<int, vector<int>>& connections, vector<vector<int>>& grid, unordered_set<int>& placed) {
    for(int i=0; i<s; i++) {
        grid[y][x] = cur;
        placed.insert(cur);
        for(int n: connections[cur]) {
            if(placed.count(n)) continue;
            int sum = connections[n].size();
            for(int e: connections[n]) {
                if(placed.count(e)) {
                    dec += d;
                    bool found = false;
                    if(check(grid,x-1,y) == e) found = true;
                    if(check(grid,x,y-1) == e) found = true;
                    if(check(grid,x+1,y) == e) found = true;
                    if(check(grid,x,y+1) == e) found = true;
                    dec -= d;
                    if(!found) goto skip;
                    sum--;
                }
            }
            if(sum > 2) continue;
            cur = n;
            break;
            skip:
        }
        dec += d;
    }
}

int main() {
    auto start = std::chrono::steady_clock::now();

    unordered_map<int, vector<int>> connections;
    string line;
    while(getline(cin, line)) {
        stringstream ss(line);
        int num;
        char c;
        ss>>num>>c;
        int b;
        while(ss>>b) {
            connections[num].push_back(b);
            connections[b].push_back(num);
            ss>>c;
        }
    }
    
    int corner = min_element(connections.begin(), connections.end(), [](const auto& a, const auto& b){
       return a.second.size() < b.second.size(); 
    })->first;
    
    const int s = sqrt(connections.size());
    vector<vector<int>> grid(s, vector<int>(s,-1));
    
    unordered_set<int> placed;
    
    int cur = corner;
    int x = 0, y = 0;
    fill(cur, x, y, x, 1, s-1, connections, grid, placed);
    fill(cur, x, y, y, 1, s-1, connections, grid, placed);
    fill(cur, x, y, x, -1, s-1, connections, grid, placed);
    fill(cur, x, y, y, -1, s-1, connections, grid, placed);
    
    const int mid = s/2 +1;
    
    for(y = 1; y<=mid; y++) {
        cur = grid[y][0];
        x = 0;
        fill(cur, x, y, x, 1, s-1, connections, grid, placed);
    }
    
    cout<<grid[mid-1][mid-1];
}
