#include <iostream>
int invoke(int x, int y, int (*f)(int,int)){
	return f(x, y);
}
int sub(int x, int y){ return x - y; }
int main(){
	int x = 4;
	int y = 3;
	printf("x:%d,y:%d,invoke(x,y,&sub)=%d\n",x,y,invoke(x,y,&sub));
}
