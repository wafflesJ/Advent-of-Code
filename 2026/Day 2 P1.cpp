#include <bits/stdc++.h>
using namespace std;

int main() {
	unordered_map<char, int> hash({{'r',0},{'o',1},{'y',2},{'g',3},{'b',4},{'v',5}});
	int res = 0;
	char c;
	int index = 0;
	while(cin>>c) {
	    int change = (hash[c]-index+6)%6;
	    if(change == 0) change = 6;
	    index = hash[c];
	    res+=change;
	}
	cout<<res;
}

