#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<vector>
#include<queue>
#include<ctime>

using namespace std;
constexpr int N=1e5+1;
int f[N];
const char sep='\n';
int re();
template<typename W>void wr(W n);
int main(){
	int n=re(),m=re();
	vector<vector<int> >a(n+1);
	for(int i=1,u,v;i<=m;++i){
		u=re();v=re();
		a[u].push_back(v);
		a[v].push_back(u);
	}
	queue<int> q;
	q.push(1);f[1]=1;
	for(int u,v;!q.empty();){
		u=q.front();
		q.pop();
		for(auto it=a[u].begin();it!=a[u].end();++it){
			v=*it;
			if(f[v]) continue;
			q.push(v);
			f[v]=u;
		}
	}
	printf("Yes\n");
	for(int i=2;i<=n;++i)
		wr(f[i]);
	return 0;
}
int re(){
	int a=0;bool f=1;
	char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())
		if(ch=='-')
			f=0;
	for(;ch>='0' && ch<='9';ch=getchar())
		a=(a<<3)+(a<<1)+(ch^48);
	return f? a:-a;
}
template<typename W>
void wr(W n){
	static char a[50];
	if(n<0){
		n=-n;
		putchar('-');
	}
	int top=0;
	do{
		a[top++]=(n%10)^48;
		n/=10;
	}while(n);
	while(top)
		putchar(a[--top]);
	putchar(sep);
}
//有参考思路
