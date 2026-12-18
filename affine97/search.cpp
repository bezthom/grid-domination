// g++ -std=c++17 -O3 search.cpp -o search && ./search
// Counts all covers of size at most 60 in each eligible affine 9 x 9 set.
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <numeric>
#include <utility>
#include <vector>
using namespace std;
using Point = pair<int,int>;
using Mask = unsigned __int128;
constexpr int N=97, cap=60, K=81, radius=N-1, L=2*N-1;
Mask bit(int i){return Mask(1)<<i;}
int sizeOf(Mask v){return __builtin_popcountll(v)+__builtin_popcountll(v>>64);}

// All sites in a translated board have relative coordinates in [-96,96]^2.
// Mark every lattice point on each determined line by stepping from both
// endpoints, once per orientation. Count holes in each translate by prefix sums.
vector<Point> translations(const vector<Point>& p, int w, int h){
    int holes[L+1][L+1]={};
    for(auto [x,y]:p) for(auto [a,b]:p){
        int g=gcd(a-x,b-y);
        if(!g) continue;
        for(int i=x+radius,j=y+radius; i>=0&&i<L&&j>=0&&j<L;
                i+=(a-x)/g,j+=(b-y)/g) holes[i+1][j+1]=1;
    }
    for(int i=1;i<=L;i++) for(int j=1;j<=L;j++)
        holes[i][j]=1-holes[i][j]+holes[i-1][j]+holes[i][j-1]-holes[i-1][j-1];
    vector<Point> ans;
    for(int cx=w;cx<N-w;cx++) for(int cy=h;cy<N-h;cy++){
        int i=radius-cx,j=radius-cy;
        if(holes[i+N][j+N]-holes[i][j+N]-holes[i+N][j]+holes[i][j]==0)
            ans.emplace_back(cx,cy);
    }
    return ans;
}

struct Search {
    vector<vector<Mask>> pairs;
    int rows[K+1][N*N];
    long long nodes=0,solutions=0;
    Mask common=0;
    Search(int m,int h){
        int x[K],y[K];
        for(int i=0;i<K;i++){x[i]=m+11*(i/9);y[i]=h+11*(i%9);}
        for(int u=0;u<N;u++)for(int v=0;v<N;v++){
            vector<Mask> t;
            Mask required=~Mask(0);
            for(int i=0;i<K;i++)for(int j=0;j<i;j++)
                if((x[i]-u)*(y[j]-v)==(x[j]-u)*(y[i]-v)){
                    t.push_back(bit(i)|bit(j));
                    required &= t.back();
                }
            if(t.empty()) throw 1;
            common |= required;
            pairs.push_back(move(t));
        }
        stable_sort(pairs.begin(),pairs.end(),[](auto& a,auto& b){return a.size()<b.size();});
        iota(rows[0],rows[0]+N*N,0);
    }
    void visit(Mask yes,Mask no,int depth,int n){
        ++nodes;
        int taken=sizeOf(yes);
        if(taken>cap)return;
        Mask need=0,used=0,options=0;
        int cost=0,priority=100000,r=0;
        for(int l=0;l<n;l++){
            int id=rows[depth][l];
            Mask forced=~Mask(0),available=0;
            int price=2,count=0;
            for(Mask e:pairs[id]){
                if(e&no) continue;
                Mask z=e&~yes;
                if(!z){price=0;break;}
                available|=z;
                forced&=z;
                if(!(z&(z-1))) price=1;
                count++;
            }
            if(!price) continue;
            if(!available) return;
            rows[depth+1][r++]=id;
            need|=forced;
            // Disjoint pools of remaining endpoints require separate payments.
            if(!(available&used)){
                used|=available;
                cost+=price;
                if(cost+taken>cap) return;
            }
            int score=sizeOf(available)*4+count;
            if(score<priority){priority=score;options=available;}
        }
        if(need){visit(yes|need,no,depth+1,r);return;}
        if(!options){
            // A smaller cover would already disprove the proposed minimum.
            if(taken!=cap) throw 2;
            ++solutions;
            cout<<"indices";
            for(int i=0;i<K;i++)if(yes&bit(i))cout<<" "<<i;
            cout<<"\n";
            return;
        }
        Mask x=options&-options;
        visit(yes,no|x,depth+1,r);
        visit(yes|x,no,depth+1,r);
    }
};
int main(){
    vector<Point> steps;
    for(int a=0;a<=12;a++)for(int b=-12;b<=12;b++)
        if(a>0||b>0)steps.emplace_back(a,b);
    int shapes=0,placements=0,valid=0;
    for(auto [a,b]:steps)for(auto [c,d]:steps){
        if(Point(a,b)>=Point(c,d)||a*d==b*c)continue;
        int w=4*(abs(a)+abs(c)),h=4*(abs(b)+abs(d));
        if(max(w,h)>48)continue;
        shapes++;
        placements+=(N-2*w)*(N-2*h);
        vector<Point> p;
        for(int i=-4;i<=4;i++)for(int j=-4;j<=4;j++)
            p.emplace_back(a*i+c*j,b*i+d*j);
        auto survivors=translations(p,w,h);
        if(survivors.empty())continue;
        if(Point(a,b)!=Point(0,11)||Point(c,d)!=Point(11,0)||survivors.size()!=81)
            return 3;
        valid+=survivors.size();
    }
    cout<<"shapes "<<shapes<<" placements "<<placements<<" feasible "<<valid<<"\n";
    if(shapes!=11880||placements!=10733320||valid!=81)return 4;
    cout<<"x y forced calls covers\n";
    for(int i=0;i<=4;i++)for(int j=i;j<=4;j++){
        Search s(i,j);
        s.visit(0,0,0,N*N);
        cout<<i<<" "<<j<<" "<<sizeOf(s.common)<<" "<<s.nodes<<" "<<s.solutions<<"\n";
        if(s.solutions!=int(i==4&&j==4))return 5;
    }
}
