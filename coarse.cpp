// Search D4-symmetric sets supported on a subgrid with constant spacing.
// For each (side, step, margin) search by cost until a cover appears.
#include <algorithm>
#include <bitset>
#include <iostream>
#include <numeric>
#include <set>
#include <string>
#include <utility>
#include <vector>
using namespace std;
using P=pair<int,int>;
using B=bitset<2048>;
struct Finder {
    int n,m=0,total=0;
    int id[125][125]{};
    vector<vector<P>> orbits;
    B all;
    vector<vector<B>> masks;
    vector<int> path;
    Finder(int k,int step,int margin) : n((k-1)*step+1+2*margin) {
        for(int x=0;x<=(n-1)/2;++x) for(int y=x;y<=(n-1)/2;++y) {
            set<P> group;
            for(int i:{x,n-1-x}) for(int j:{y,n-1-y}){
                group.insert({i,j});group.insert({j,i});
            }
            for(auto [i,j]:group) id[i][j]=total;
            all.set(total++);
            if(x>=margin && (x-margin)%step==0 && (y-margin)%step==0)
                orbits.emplace_back(group.begin(),group.end());
        }
        sort(orbits.begin(),orbits.end(),[](auto& a,auto& b){
            return a.size()!=b.size()?a.size()<b.size():a.front()<b.front();
        });
        m=orbits.size();
        masks.assign(m,vector<B>(m));
        for(int i=0;i<m;++i) for(int j=0;j<=i;++j) {
            // Symmetry lets us fix the first endpoint in each orbit.
            auto [x,y]=orbits[i][0];
            for(auto [a,b]:orbits[j]){
                int g=gcd(x-a,y-b);
                if(!g) continue;
                int dx=(x-a)/g,dy=(y-b)/g;
                for(int s:{1,-1}) {
                    int u=x,v=y;
                    while(u>=0 && v>=0 && u<n && v<n) {
                        masks[i][j].set(id[u][v]);
                        u+=s*dx;v+=s*dy;
                    }
                }
            }
        }
    }
    bool solve(int start,int left,const B& hit) {
        if(hit==all) return true;
        for(int i=start;i<m;++i) {
            int w=orbits[i].size();
            if(w>left) break;
            if(w<left && (left-w)%4!=0) continue;
            if(left>w && (i+1==m || int(orbits[i+1].size())>left-w)) continue;
            B next=hit|masks[i][i];
            for(int j:path) next |= masks[i][j];
            path.push_back(i);
            if(solve(i+1,left-w,next)) return true;
            path.pop_back();
        }
        return false;
    }
};
int main(int argc,char** argv){
    if(argc!=4) return 1;
    int k=stoi(argv[1]),step=stoi(argv[2]),margin=stoi(argv[3]);
    if(k<2 || step<1 || margin<0 || (k-1)*step+1+2*margin>124) return 1;
    Finder f(k,step,margin);
    B possible;
    for(auto& row:f.masks)for(auto& b:row) possible|=b;
    if(possible!=f.all) return 0;
    for(int cost=4;cost<=min(96,f.n);++cost) {
        if(cost%4>1 || (cost%4 && !(k%2))) continue;
        if(!f.solve(0,cost,{})) continue;
        int actual=0;
        for(int i:f.path)actual+=f.orbits[i].size();
        cout<<f.n<<','<<k<<','<<step<<','<<margin<<','<<actual<<',';
        for(size_t j=0;j<f.path.size();++j){
            auto [x,y]=f.orbits[f.path[j]][0];
            if(j)cout<<' ';
            cout<<x<<':'<<y;
        }
        cout<<endl;
        break;
    }
}
