// Exact D4-invariant geometric domination, ordinary Euclidean lines.
// g++ -std=c++17 -O3 enumerate.cpp -o enumerate && ./enumerate
#include <algorithm>
#include <string>
#include <bitset>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>
using namespace std;
using Point = pair<int,int>;
using Mask = bitset<256>;
struct Search {
    int n, m = 0;
    vector<vector<Point>> orbit;
    int id[42][42]{};
    vector<vector<Mask>> cover;
    vector<int> chosen;
    Mask full;
    struct Result {
        int best;
        uint64_t count = 0;
        vector<int> example;
        void see(int cost, const vector<int>& v) {
            if (cost < best || (cost == best && count == 0)) { best = cost; count = 0; example = v; }
            if (cost == best) ++count;
        }
    };
    Result dom, ind;

    Search(int side, int limit): n(side), dom{limit,0,{}}, ind{limit,0,{}} {
        // Every orbit has exactly one representative 0 <= x <= y <= (n-1)/2.
        for(int x=0;x<=(n-1)/2;++x) for(int y=x;y<=(n-1)/2;++y) {
            set<Point> o;
            for(int i:{x,n-1-x}) for(int j:{y,n-1-y}) {
                o.emplace(i,j); o.emplace(j,i);
            }
            orbit.emplace_back(o.begin(),o.end());
        }
        sort(orbit.begin(),orbit.end(),[](auto& a,auto& b){
            return a.size()!=b.size() ? a.size()<b.size() : a.front()<b.front();
        });
        m=orbit.size();
        for(int i=0;i<m;++i) {
            full.set(i);
            for(auto [x,y]:orbit[i]) id[x][y]=i;
        }
        cover.assign(m,vector<Mask>(m));
        // Mark every orbit containing a third site on a secant.
        for(int i=0;i<m;++i) for(int j=0;j<=i;++j) {
            for(auto [x,y]:orbit[i]) for(auto [a,b]:orbit[j]) {
                if(x==a && y==b) continue;
                int g=gcd(x-a,y-b), dx=(a-x)/g, dy=(b-y)/g;
                for(int sign:{-1,1}) {
                    int u=x+sign*dx, v=y+sign*dy;
                    while(u>=0 && v>=0 && u<n && v<n) {
                        if(u!=a || v!=b) cover[i][j].set(id[u][v]);
                        u+=sign*dx; v+=sign*dy;
                    }
                }
            }
            cover[j][i]=cover[i][j];
        }
    }

    void visit(int start, int cost, Mask used, Mask third) {
        bool ok=(used & third).none();
        if(cost>=2 && (used | third)==full) {
            dom.see(cost,chosen);
            if(ok) ind.see(cost,chosen);
            return; // A proper superset is larger, and cannot restore independence.
        }
        int bound=ok ? max(dom.best,ind.best) : dom.best;
        for(int i=start;i<m;++i) {
            int next=cost+int(orbit[i].size());
            if(next>bound) break;
            if(next>dom.best && (!ok || third[i])) continue;
            Mask more=third | cover[i][i];
            for(int j:chosen) more |= cover[i][j];
            Mask selected=used;
            selected.set(i);
            if(next>dom.best && (selected & more).any()) continue;
            chosen.push_back(i);
            visit(i+1,next,selected,more);
            chosen.pop_back();
        }
    }

    void report(const char* type, const Result& r, int limit) {
        if(r.best>limit || !r.count) throw runtime_error("increase cost limit");
        cout<<n<<','<<type<<','<<r.best<<','<<r.count<<',';
        for(size_t k=0;k<r.example.size();++k) {
            auto [x,y]=orbit[r.example[k]].front();
            if(k) cout<<' ';
            cout<<x<<':'<<y;
        }
        cout<<endl;
    }
};
int main(int argc,char** argv) {
    int lo=argc>1?stoi(argv[1]):2, hi=argc>2?stoi(argv[2]):40;
    if(lo<2 || hi>40 || lo>hi) return 1;
    cout<<"n,problem,size,count,representatives"<<endl;
    for(int n=lo;n<=hi;++n) {
        int limit=argc>3?stoi(argv[3]):36;
        Search s(n,limit);
        s.visit(0,0,{},{});
        s.report("D",s.dom,limit);
        s.report("I",s.ind,limit);
    }
}
