// LR(0) Items - Compact Version
#include <iostream>
#include <vector>
#include <tuple>
#include <set>
#include <algorithm>
using namespace std;

vector<pair<string,string>> P;

vector<tuple<string,string,int>> closure(vector<tuple<string,string,int>> I) {
    for (int i = 0; i < (int)I.size(); i++) {
        char B = get<1>(I[i])[get<2>(I[i])];
        for (auto& [l,r] : P)
            if (l[0] == B && !count(I.begin(), I.end(), make_tuple(l,r,0)))
                I.push_back({l, r, 0});
    }
    return I;
}

vector<tuple<string,string,int>> go(vector<tuple<string,string,int>> I, char X) {
    vector<tuple<string,string,int>> J;
    for (auto& [l,r,d] : I)
        if (d < (int)r.size() && r[d] == X) J.push_back({l,r,d+1});
    return J.empty() ? J : closure(J);
}

int main() {
    int n; cin >> n;
    string s0;
    for (int i = 0; i < n; i++) {
        string p; cin >> p;
        int a = p.find("->"); 
        string L = p.substr(0,a), R = p.substr(a+2);
        if (i == 0) s0 = L;
        P.push_back({L, R});
    }
    P.insert(P.begin(), {s0+"'", s0});

    set<char> syms;
    for (auto& [l,r] : P) for (char c : r) syms.insert(c);

    vector<vector<tuple<string,string,int>>> C = {closure({{s0+"'", s0, 0}})};
    for (int i = 0; i < (int)C.size(); i++)
        for (char X : syms) {
            auto g = go(C[i], X);
            if (!g.empty() && !count(C.begin(), C.end(), g)) C.push_back(g);
        }

    for (int i = 0; i < (int)C.size(); i++) {
        cout << "I" << i << ":\n";
        for (auto& [l,r,d] : C[i])
            cout << "  " << l << " -> " << r.substr(0,d) << "." << r.substr(d) << "\n";
        for (char X : syms) {
            auto g = go(C[i], X);
            if (!g.empty())
                cout << "  Goto(I" << i << "," << X << ") = I"
                     << (find(C.begin(),C.end(),g)-C.begin()) << "\n";
        }
        cout << "\n";
    }
}
