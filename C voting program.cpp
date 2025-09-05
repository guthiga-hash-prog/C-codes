#include<stdio.h>
int main(){
	int Age;
	printf("Enter your Age?");
	scanf("%d",& Age);

if (Age>=18){

printf("Congratulations you are allowed to vote");
}

else if (Age<18){

printf("Sorry you are not allowed to vote!!");
}
 return 0;
}