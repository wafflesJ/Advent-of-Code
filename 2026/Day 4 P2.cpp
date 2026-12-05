#include <bits/stdc++.h>
using namespace std;

bool equal(string line, string code, int j) {
    for(int i=0; i<line.size(); i++) {
        if(line[i] == '?') continue;
        int index = (i+j)%code.size();
        if(code[index] == '?') code[index] = line[i];
        if(line[i] != code[index]) return false;
    }
    return true;
}

int main() {
	string read;
	string line = "";
	while(cin>>read) line += read;
    for(int i=1; i<=line.size(); i++) {
        for(int j=0; j<i; j++) {
            if(equal(line, line.substr(j,i), j)) {
                cout<<i;
                return 0;
            }
        }
    }
}
