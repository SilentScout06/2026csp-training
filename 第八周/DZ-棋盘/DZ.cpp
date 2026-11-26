#include<type_traits>
#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<queue>
using namespace std;
#define mk make_pair
constexpr int N=101;
int m,mp[N][N];
const int dx[]={0,1,0,-1},
		  dy[]={1,0,-1,0};
int dis[N][N];
void init(){
	for(int i=0;i<=m;++i){
		for(int j=0;j<=m;++j){
			dis[i][j]=-1;
			mp[i][j]=-1;
		}
	}
}
/*
void bfs(){
	queue<pair<int,int> > q;
	q.push(mk(1,1));
	dis[1][1]=0;
	
}
*/
int minn=N*N*N;
void dfs(int x,int y,int coin){
	if(coin>=minn){
		return;
	}
	if(x==m&&y==m){
		minn=min(minn,coin);
		return;
	}
	for(int i=0,cx,cy;i<4;++i){
		cx=x+dx[i];cy=y+dy[i];
		if(cx>0&&cy>0&&cx<=m&&cy<=m&&dis[cx][cy]==-1){
			dis[cx][cy]=0;
			if(mp[x][y]==mp[cx][cy]){
				dfs(cx,cy,coin);
			}
			else if(mp[cx][cy]>=0){
				dfs(cx,cy,coin+1);
			}else{
				dfs(cx,cy,coin+2);
			}
			dis[cx][cy]=-1;
		}
	}
}
int main(){
	ios::sync_with_stdio(0);
	int n;cin>>m>>n;
	init();
	for(int i=1,x,y,c;i<=n;++i){
		cin>>x>>y>>c;
		mp[x][y]=c;
	}
//	bfs();
	dfs(1,1,0);
	cout<<(minn==N*N*N? -1:minn);
	return 0;
}
