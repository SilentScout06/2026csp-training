#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<cmath>
using namespace std;
inline bool pd(int n,int* a,int *b){
	for(int i=1;i<=n;++i){
		if(a[i]!=b[i])
			return 0;
	}
	return 1;
}
int a[9],b[9];
int perm[9];
int main(){
	int n,ans1=0,ans2=0,i=0;cin>>n;
	for(int i=1;i<=n;++i) cin>>a[i];
	for(int i=1;i<=n;++i) cin>>b[i],perm[i]=i;
	do{
		++i;
		if((!ans1)&&pd(n,a,perm)){
			ans1=i;
		}
		if((!ans2)&&pd(n,b,perm)){
			ans2=i;
		}
	}while(next_permutation(perm+1,perm+n+1));
	cout<<abs(ans1-ans2);
	return 0;
}
