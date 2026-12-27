#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>
#include<queue>
#include<ctime>
#define mk make_pair 
using namespace std;
constexpr int N=2e3+1;
int h,w,sx,sy,ex,ey;
int dx[]={0,1,0,-1},
	dy[]={1,0,-1,0};
char mp[N][N];
vector<vector<pair<int,int> > >pos(26);
queue<pair<int,int> > q;
int main(){
	cin>>h>>w;
	char ch;
	for(int i=1;i<=h;++i){
		for(int j=1;j<=w;++j){
			cin>>mp[i][j];
			ch=mp[i][j];
			if(ch=='S') 
				sx=i,sy=j;
			else if(ch=='G')
				ex=i,ey=j;
			else if(ch>='a'&&ch<='z')
				pos[ch-'a'].push_back(mk(i,j));
		}	
	}
	vector<vector<int> > dis(h+1,vector<int>(w+1,-1));
	dis[sx][sy]=0;
	q.push(mk(sx,sy));
	for(int x,y,cx,cy;!q.empty();){
		x=q.front().first;
		y=q.front().second;
		q.pop();
		for(int i=0;i<4;++i){
			cx=x+dx[i];cy=y+dy[i];
			if(cx>0&&cx<=h&&cy>0&&cy<=w
			   &&mp[cx][cy]!='#'&&dis[cx][cy]==-1){
				dis[cx][cy]=dis[x][y]+1;
				q.push(mk(cx,cy));
				
			}
		}
		ch=mp[x][y];
		if(ch>='a'&&ch<='z'){
			for(auto it=pos[ch-'a'].begin();
				it!=pos[ch-'a'].end();++it){
				cx=it->first;
				cy=it->second;
				if(dis[cx][cy]!=-1)
					continue;
				dis[cx][cy]=dis[x][y]+1;
				q.push(mk(cx,cy));
			}
			pos[ch-'a'].clear();
		}
	}
	cout<<dis[ex][ey];
	return 0;
}
//有参考思路
