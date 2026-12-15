#include<type_traits>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<vector>
#include<queue>

namespace FastIO{
	template<typename R>
	typename std::enable_if<std::is_integral<R>::value, R>::type
	re(){
		R a=0;bool f=1;
		int ch=getchar();
		for(;(ch!='-')&&(ch<'0'||ch>'9');ch=getchar());
		if(ch=='-'){
			f=0;ch=getchar();
		}
		for(;ch>='0'&&ch<='9';ch=getchar())
			a=(a<<3)+(a<<1)+(ch^48);
		return f? a:-a;
	}
	template<typename W>
	typename std::enable_if<std::is_integral<W>::value>::type
	wr(W n){
		char a[50];int top=0;
		if(n<0){
			putchar('-');n=-n;
		}
		do{
			a[top++]=(n%10)^48;
			n/=10;
		}while(n);
		while(top)
			putchar(a[--top]);
	}
	void wr(const char* s){
		while(*s)
			putchar(*s++);
	}
	void wr(std::string& s){
		wr(s.c_str());
	}
	void wr(char ch){
		putchar(ch);
	}
	void wrln(){
		putchar('\n');
	}
	template<typename W>
	void wrln(W n){
		wr(n);putchar('\n');
	}
	template<typename W,typename... Args>
	void wr(W n,Args... args){
		wr(n);
		putchar(' ');
		wr(args...);
	}
	template<typename W,typename... Args>
	void wrln(W n,Args... args){
		wr(n,args...);
		putchar('\n');
	}
}
using namespace std;
using namespace FastIO;

constexpr int N=160005;
int rec[N][2];
int main(){
	int n=re<int>(),m=re<int>();
	vector<vector<int> >a(n+1);
	vector<vector<int> >b(n+1);
	vector<int> d1(n+1,-1);
	vector<int> dn(n+1,-1);
	for(int i=1,u,v;i<=m;++i){
		u=re<int>();v=re<int>();
		a[u].push_back(v);
		b[v].push_back(u);
		rec[i][0]=u;
		rec[i][1]=v;
	}
	auto bfs=[&](){
		queue<int> q;
		q.push(1);
		d1[1]=0;
		for(int u,v;!q.empty();){
			u=q.front();
			q.pop();
			for(auto it=a[u].begin();it!=a[u].end();++it){
				v=*it;
				if(d1[v]!=-1)
					continue;
				d1[v]=d1[u]+1;
				q.push(v);
			}
		}
		q.push(n);
		dn[n]=0;
		for(int u,v;!q.empty();){
			u=q.front();
			q.pop();
			for(auto it=b[u].begin();it!=b[u].end();++it){
				v=*it;
				if(dn[v]!=-1)
					continue;
				dn[v]=dn[u]+1;
				q.push(v);
			}
		}
	};
	bfs();
	auto bfs1=[&](int k){
		queue<int> q;
		q.push(1);
		vector<int> dans(n+1,-1);
		dans[1]=0;
		for(int u,v;!q.empty();){
			u=q.front();
			q.pop();
			for(auto it=a[u].begin();it!=a[u].end();++it){
				v=*it;
				if(u==rec[k][0]&&v==rec[k][1])
					continue;
				if(dans[v]!=-1)
					continue;
				dans[v]=dans[u]+1;
				q.push(v);
			}
		}
		return dans[n];
	};
	for(int i=1,u,v;i<=m;++i){
		u=rec[i][0];v=rec[i][1];
		if(d1[n]==-1){
			wrln(-1);
		}else if(d1[u]+dn[v]+1==d1[n]){
			wrln(bfs1(i));
		}else{
			wrln(d1[n]);
		}
	}
	return 0;
}
