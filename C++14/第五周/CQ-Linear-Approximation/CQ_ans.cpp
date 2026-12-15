#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>
#include<cmath>

using namespace std;
using i64=long long;

constexpr int N=2e5+1;
i64 a[N];
template<typename R>R re();
int main(){
	int n=re<int>();
	for(int i=1;i<=n;++i){
		a[i]=re<i64>()-i;
	}
	sort(a+1,a+n+1);
	i64 mid=a[(n+1)>>1],ans=0ll;
	for(int i=1;i<=n;++i){
		ans+=labs(a[i]-mid);
	}
	cout<<ans;
	return 0;
}
template<typename R>
R re(){
	R a=0;bool f=1;
	char ch=getchar();
	for(;ch<'0'||ch>'9';ch=getchar())
		if(ch=='-')
			f=0;
	for(;ch>='0' && ch<='9';ch=getchar())
		a=(a<<3)+(a<<1)+(ch^48);
	return f? a:-a;
}
// 有参考思路
// 不知道为什么求平均值没有,反而求中位数有用
