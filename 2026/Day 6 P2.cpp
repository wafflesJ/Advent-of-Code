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

pair<int,int> find(int n, vector<vector<int>>& grid) {
    for(int i=0; i<grid.size(); i++)
        for(int j=0; j<grid.size(); j++)
            if(grid[i][j] == n) return {j, i};
    return {0,0};
}


pair<int, int> rot(int x, int y, int r, bool flip, int n) {
    if (flip) x = n - 1 - x;
    if (r == 0) return {x, y};
    if (r == 1) return {y, n - 1 - x};
    if (r == 2) return {n - 1 - x, n - 1 - y};
    return {n - 1 - y, x};
}


int main() {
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
    
    for(y = 1; y<s-1; y++) {
        cur = grid[y][0];
        x = 0;
        fill(cur, x, y, x, 1, s-1, connections, grid, placed);
    }
    
    cout<<"Part 1: "<<grid[mid-1][mid-1];
    
    pair<int,int> n1 = find(1, grid);
    pair<int,int> n2 = find(2, grid);
    pair<int,int> n3 = find(3, grid);
    pair<int,int> n2026 = find(2026, grid);
    
    pair<int,int> target1 = {47, 30};
    pair<int,int> target2 = {29, 59};
    pair<int,int> target3 = {56,35};

    for(int flip = 0; flip < 2; flip++) {
        for(int r = 0; r < 4; r++) {
            pair<int, int> t1 = rot(n1.first, n1.second, r, flip, s);
            pair<int, int> offset = {target1.first - t1.first, target1.second - t1.second};
            
            pair<int, int> t2 = rot(n2.first, n2.second, r, flip, s);
            t2 = {t2.first + offset.first, t2.second + offset.second};
            
            pair<int, int> t3 = rot(n3.first, n3.second, r, flip, s);
            t3 = {t3.first + offset.first, t3.second + offset.second};

            if(t2 == target2 && t3 == target3) {
                pair<int, int> res = rot(n2026.first, n2026.second, r, flip, s);
                res = {res.first + offset.first, res.second + offset.second};
                cout<<"\nPart 2: "<<res.first<<","<<res.second<<endl;
                return 0;
            }
        }
    }
}
