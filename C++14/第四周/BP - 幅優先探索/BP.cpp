#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<queue>
#include<ctime>

using namespace std;
constexpr int N=52;
int R,C,sx,sy,ex,ey;
char mp[N][N];
int dx[]={1,0,-1,0},
	dy[]={0,1,0,-1};
queue<pair<int,int> >q;
int ans[N][N];
bool f[N][N];
void bfs(){
	f[sx][sy]=1;
	ans[sx][sy]=0;
	q.push(make_pair(sx,sy));
	for(int x,y,cx,cy;!q.empty();){
		x=q.front().first;
		y=q.front().second;
		q.pop();
		for(int i=0;i<4;++i){
			cx=x+dx[i];
			cy=y+dy[i];
			if(cx>0&&cx<=R&&cy>0&&cy<=C
			   &&!f[cx][cy]&&mp[cx][cy]!='#'){
				q.push(make_pair(cx,cy));
				ans[cx][cy]=ans[x][y]+1;
				f[cx][cy]=1;
			}
		}
	}
}
int main(){
	cin>>R>>C>>sx>>sy>>ex>>ey;
	for(int i=1;i<=R;++i){
		for(int j=1;j<=C;++j)
			cin>>mp[i][j];
	}
	bfs();
	cout<<ans[ex][ey]<<endl;
	return 0;
}
