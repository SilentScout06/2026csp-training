#include<algorithm> 
#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
const int N=1e6;
int top1,top2;
int a[N],b[N];
void linit(){
	for(int i=1;i*7<=N;++i)	
		a[++top1]=i*7;
	for(int i=1;i*6<=N;++i)	
		b[++top2]=6*i;
}
bool bfind(int x){
	int l=1,r=top1,md=(l+r)>>1;
	while(l<=r){
		md=(l+r)>>1;
		if(b[md]<x){
			l=md+1;
		}
		else if(b[md]>x){
			r=md-1;
		}
		else{
			return 1;
		}
	}
	return 0;
}
int main(){
	linit();
	int n,ans=0;cin>>n;
	if(n%6==0) ++ans;
	if(n%7==0) ++ans;
	for(int i=1;a[i]<=n&&i<=top1;++i){
		if(bfind(n-a[i])){
//			cout<<a[i]<<" "<<n-a[i]<<"\n";
			++ans;
		}
	}
	cout<<(ans? ans:-1);
	return 0;
}