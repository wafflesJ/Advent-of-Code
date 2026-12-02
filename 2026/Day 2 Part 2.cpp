#include <bits/stdc++.h>
using namespace std;

int main() {
	unordered_map<char, int> hash({{'r',0},{'o',5},{'y',4},{'g',3},{'b',2},{'v',1}});
	char c;
	int count[6] = {0,0,0,0,0,0};
	while(cin>>c) {
	    count[hash[c]]++;
	}
	for(int i=0; i<6; i++) {
	    for(int j=0; j<count[i]; j++)
	        cout<<"rvbgyo"[i];
	}
}
