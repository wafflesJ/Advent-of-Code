#include <bits/stdc++.h>
using namespace std;

pair<int, int> parse(string& button) {
    pair<int, int> res = {0,0};
    
    if(button == "oct") res.first = 4;
    else if(button == "bksp") res.first = 5;
    else if (button[0] == '*') res.first = 1;
    else if (button[0] == '/') res.first = 2;
    
    if (res.first < 4) {
        int sum = 0, i = res.first != 0;
        button += ' ';
        while(button[i] <= '9' && button[i] >= '0') {
            sum *= 10;
            sum += button[i]-'0'; 
            i++;
        }
        if(button[i] == '-') {
            res.first = -(sum+1);
            sum = 0;
            i += 2;
            while(button[i] <= '9' && button[i] >= '0') {
                sum *= 10;
                sum += button[i]-'0'; 
                i++;
            }
        }
        res.second = sum;
    }
    button = "";
    return res;
}

inline long oct(long n) {
    int r = -1;
    long res = 0;
    long mul = 1;
    while(r != 0 || n != 0) {
        r = n&7;
        res += mul*r;
        mul *= 10;
        n /= 8;
    }
    return res;
}

int dfs(long num, vector<pair<int, int>>& buttons, unordered_map<long, int>& used, int i) {
    int res = 0;
    
    for(auto button: buttons) {
        int n = num;
        if(button.first == 0) {
            n *= 10;
            n += button.second;
        } else if(button.first == 1) {
            n *= button.second;
        } else if(button.first == 2) {
            n /= button.second;
        } else if(button.first < 0) {
            string s = to_string(n);
            for(char& c: s) if(c-'0' == -button.first - 1) c = button.second+'0';
            n = stol(s);
        } else if(button.first == 4) {
            n = oct(n);
        } else if(button.first == 5) {
            n /= 10;
        }
        if(n > 9999) continue;
        auto it = used.find(n);
        if(it == used.end()) res += n;
        else if(it->second <= i) continue;
        used[n] = i;
        res += dfs(n, buttons, used, i+1);
    }
    
    return res;
}

int main() {
	vector<pair<int, int>> buttons;
	char c;
	string read = "";
	while(cin>>c) {
	    if (c == '[' || c == ' ') continue;
	    if (c == ']') buttons.push_back(parse(read));
	    else read += c;
	}
	unordered_map<long, int> used;
    cout<<dfs(0, buttons, used, 0);
}
