#include <bits/stdc++.h>
using namespace std;

int main() {
    unordered_map<int,int> hash;
    int n;
    while(cin>>n)
        hash[n]++;
    priority_queue<pair<int,int>,vector<pair<int,int>>, greater<pair<int,int>>> top;
    for(auto [k, v]: hash) {
        top.push({v, k});
        if(top.size()>3) 
            top.pop();
    }
    int res = 1;
    while(!top.empty()) {
        res *= top.top().second;
        top.pop();
    }
    cout<<res;
}
