#include <iostream>
using namespace std;
void chuyen(int n,char a,char b){
	cout<<"\n chuyen dia thu "<<n<<" tu coc  "<<a<<" sang coc  "<<b; 
} 
void thaphanoi(int n,char a, char b,char c){
	if (n==1){
		chuyen(1,a,c );
	} 
	else {
		thaphanoi(n-1,a,c,b);
		chuyen(n,a,c);
		thaphanoi(n-1,b,a,c) ;
	} 
}
int main(){
	int n;
	char a='A',b='B' ,c='C';
	cout<<"nhap so luong dia can chuyen  :";cin>>n; 
	thaphanoi(n,a,b,c) ;
} 
