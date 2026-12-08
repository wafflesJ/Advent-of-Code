#include <bits/stdc++.h>
using namespace std;

int main() {
    string seed, word;
    long long start, l;
    cin>>word>>seed>>word>>word>>start>>word>>word>>l;
    string str = seed+seed[0];
    long long n = 2;
    deque<char> copy(1);
    while(str.size() <= start+l) {
        copy.pop_back();
        copy.push_front(str[n-1]);
        copy.push_front(str[n]);
        str.append(copy.begin(), copy.end());
        n+=2;
    }
    cout<<str.substr(start-1, l);
}
