#include <bits/stdc++.h>
using namespace std;

int main() {
	vector<set<int>> trees;
	vector<string> lines;
	string read;
	int i=0;
	while(cin>>read) {
	    lines.push_back(read);
	    if(i==0) trees.resize(read.size());
	    for(int j=0; j<read.size(); j++) {
	        if(read[j] == '#') 
	            trees[j].insert(i);
	    }
	    i++;
	}
	int height = i;
	int res = 0;
	for(i = 0; i<trees.size(); i++) {
	    set<int>& col = trees[i];
	    for(auto it = col.begin(); it!= col.end(); it++) {
	        for(int _i = i; _i<trees.size(); _i++) {
	            set<int>& colb = trees[_i];
	            for(auto itb = colb.upper_bound(*it); itb!= colb.end(); itb++) {
	                const int _x = _i - i;
	                const int _y = *itb - *it;
	                int x = _i - _y;
	                int y = *itb + _x;
	                if(x >= 0 && x < trees.size() && y >= 0 && y < height) {
	                    if(lines[y][x] == '#') {
	                        x -= _x;
	                        y -= _y;
        	                if(x >= 0 && x < trees.size() && y >= 0 && y < height) {
        	                    if(lines[y][x] == '#') res++;
        	                }
	                    }
	                }
	            }
	        }
	    }
	}
	cout<<res;
}
