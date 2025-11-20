#include<stdio.h>

	struct Car {
		 char model [100];
		 int nam ;
		 char gia [100];
		 
	};
	int main(){
			struct Car mycar;
	
	printf (" hang xe cua toi ");
	fgets(mycar.model , sizeof(mycar.model),stdin);
	
	printf (" nam mua  ");
	scanf ("%d",& mycar.nam);
	getchar();
	
	printf (" toi mua xe nay voi gia  ");
	fgets(mycar.gia , sizeof(mycar.gia),stdin);

	
	printf(" hang %s \n",mycar.model);
	printf(" nam mua %d \n",mycar.nam);
	printf(" gia  %s \n",mycar.gia );
	
	return 0;
	
		
	}

