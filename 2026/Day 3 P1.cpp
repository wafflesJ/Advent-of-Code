#include <bits/stdc++.h>
using namespace std;

int main() {
	string line;
	vector<string> lines;
    while(cin>>line) {
        lines.push_back(line);
    }
    int res = 0;
    for(int i=0; i<lines.size(); ++i) {
        for(int j=0; j<lines[i].size(); ++j) {
            if(lines[i][j] == '.') continue;
            int _j = j+1, _i = i+1;
            while(_j<lines[0].size() && _i<lines.size()) {
                if(lines[_i][_j] == '#') {
                    if(lines[i][_j] == '#')
                        if(lines[_i][j] == '#')
                            ++res;
                }
                ++_i;
                ++_j;
            }
        }
    }
    cout<<res;
}
