#include<algorithm> 
#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
int main(){
	string S;
	getline(cin,S);
	auto k=S.find("laizhi",0);
	int ans=0;
	for(;k!=string::npos;){
		++ans;
		k=S.find("laizhi",k+1);
	}
	cout<<ans;
	return 0;
}