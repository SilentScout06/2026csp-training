#include<algorithm>
#include<iostream>
#include<cstring>
#include<cstdio>
#include<chrono>
#include<random>
#include<ctime>

using namespace std;

constexpr int MOD=1e9+7;
constexpr int N=1e5+1;
int dp[9]={1};
string tar="chokudai";
int main(){
	ios::sync_with_stdio(false);
	cin.tie(nullptr);
	cout.tie(nullptr);
	string s;cin>>s;
	int len=s.length();
	for(int i=0;i<len;++i){
		for(int j=8;j>0;--j){
			if(s[i]==tar[j-1]){
				dp[j]=(dp[j]+dp[j-1])%MOD;
			}
		}
	}
	cout<<dp[8];
	return 0;
}
