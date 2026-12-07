#include <bits/stdc++.h>
using namespace std;

struct node {
    int x, y, status;
    string first, second;
    
    tuple<int,int,bool> solve(unordered_map<string, vector<node>>& rules) {
        if(status == 0) return {x,y,true};
        if(status == 1) {
            vector<node>& roots = rules[first];
            for(int i=0; i<roots.size(); i++) {
                tuple<int,int,bool> res = roots[i].solve(rules);
                if(get<2>(res)) {
                    get<0>(res) += x;
                    get<1>(res) += y;
                    return res;
                }
            }
            return {0,0,0};
        }
        vector<node>& rootsA = rules[first];
        tuple<int,int,bool> resA = {0,0,0};
        for(int i=0; i<rootsA.size(); i++) {
            resA = rootsA[i].solve(rules);
            if(get<2>(resA)) break;
        }
        vector<node>& rootsB = rules[second];
        tuple<int,int,bool> resB = {0,0,0};
        for(int i=0; i<rootsB.size(); i++) {
            resB = rootsB[i].solve(rules);
            if(get<2>(resB)) break;
        }
        if(!(get<2>(resA) && get<2>(resB))) return {0,0,0};
        return {
            (get<0>(resA) + get<0>(resB)) / 2,
            (get<1>(resA) + get<1>(resB)) / 2,
            true
        };
    }
};

void parse(unordered_map<string, vector<node>>& rules) {
    string line;
    while(getline(cin, line)) {
        stringstream ss(line);
        char c = ss.get();
        int n;
        string id = "";
        while(c != ' ') {
            id += c;
            c = ss.get();
        }
        ss.get(); ss.get(); ss.get();
        node newNode;
        c = ss.peek();
        if(c == 'a') {
            ss>>c>>c>>n;
            newNode.x = n;
            ss>>c>>n;
            newNode.y = n;
            newNode.status = 0;
        } else if(c == 'b') {
            for(int i=0; i<8; i++) ss.get();
            string next = "";
            c = ss.get();
            while(c != ' ') {
                next += c;
                c = ss.get();
            }
            newNode.first = next;
            next = "";
            for(int i=0; i<4; i++) ss.get();
            while(ss>>c) next+=c;
            newNode.second = next;
            newNode.status = 2;
        } else {
            ss>>n;
            newNode.x = n;
            ss.get();
            ss>>n;
            newNode.y = n;
            for(int i=0; i<6; i++) ss.get();
            string next = "";
            while(ss>>c) next+=c;
            newNode.first = next;
            newNode.status = 1;
        }
        rules[id].push_back(newNode);
    }
}

int main() {
	unordered_map<string, vector<node>> rules;
    parse(rules);
    node ans = {0,0,1,"SHOVEL"};
    tuple<int,int,bool> res = ans.solve(rules);
    cout<<get<0>(res)<<","<<get<1>(res);
}
