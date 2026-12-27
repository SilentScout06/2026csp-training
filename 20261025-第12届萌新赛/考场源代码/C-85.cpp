#include<algorithm> 
#include<iostream>
#include<cstring>
#include<cstdio>
using namespace std;
int main(){
	int a,b,c;
	cin>>a>>b>>c;
	if((a<0||a>249)||b<0||b>249||c<0||c>249){
		printf("kale");
		exit(0);
	}
	int ans=a+b+c;
	if(ans<=175){
		printf("zhb");
	}else if(ans>175&&ans<425){
		printf("pgh");
	}else{
		printf("accepted");
	}
	return 0;
}
