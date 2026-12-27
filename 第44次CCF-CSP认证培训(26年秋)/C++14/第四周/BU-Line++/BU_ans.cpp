#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<cmath>
#include<ctime>

using namespace std;

constexpr int N=2e3+1;
int ans[N];
const char sep='\n';
int re();
template<typename W>void wr(W n);
int main(){
	int n=re(),x=re(),y=re();
	for(int i=1,dis;i<n;++i){
		for(int j=i+1;j<=n;++j){
			dis=min(j-i,
					min(abs(i-x)+1+abs(y-j),
						abs(i-y)+1+abs(x-j)));
			++ans[dis];
		}
	}
	for(int i=1;i<n;++i){
		wr(ans[i]);
	}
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
// 有参考思路
