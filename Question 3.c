#include <stdio.h>
#include <string.h>

struct employee{
	char employeeid[10];
	char name[30];
	char designation[20];
	int salary;
	};
	
void displayemployees(struct employee employeesdata[],int n){
	printf("\n----------------  E M P L O Y E E    D A T A  -------------------\n");
	printf("SN\t|\tID\t|\tName\t|Designation\t|Salary");
	int i;
	for(i=0;i<n;i++){
		printf ("\n%d\t|",i+1);
		printf ("%s\t|",employeesdata[i].employeeid);
		printf ("%s\t|",employeesdata[i].name);
		printf ("%s\t|",employeesdata[i].designation);
		printf ("%d",employeesdata[i].salary);
}	
	printf("\n-----------------------------------------------------------------\n");
}

void findhighestsalary(struct employee employeesdata[],int n){
	int i,j,highest=0;
	for (i=0;i<n;i++){
		if(employeesdata[i].salary>highest){
			highest=employeesdata[i].salary;
			j=i;
		}
	}
	printf("\n----- Highest Salary Employee Data ------\n");
	printf("Employee ID: %s\n",employeesdata[j].employeeid);
	printf("Employee Name: %s\n",employeesdata[j].name);
	printf("Employee Designation: %s\n",employeesdata[j].designation);
	printf("Employee Salary: %d\n",employeesdata[j].salary);
}

void searchemployee(struct employee employeesdata[],int n){
	int method,i,found=0;
	char search[30];
	printf("\nEnter search method (1.ID / 2.Name): ");
	scanf("%d",&method);
	if (method==1){
		printf("\nEnter Employee ID: ");
		scanf(" %[^\n]",search);
		for (i=0;i<n && found==0;i++){
			if (strcmp(employeesdata[i].employeeid,search)==0){
				found=1;
			}
		}
	}
	else if (method==2){
		printf("\nEnter Employee Name: ");
		scanf(" %[^\n]",search);
		for (i=0;i<n && found==0;i++){
			if (strcmp(employeesdata[i].name,search)==0){
				found=1;
			}
		}
	}
	else {
		printf("\nInvalid input.\n");
		return;
	}
	if (found==0){
		printf("\nEmployee not found.\n");
		return;
	}
	printf("\n----- Searched Employee Data ------\n");
	printf("Employee ID: %s\n",employeesdata[i-1].employeeid);
	printf("Employee Name: %s\n",employeesdata[i-1].name);
	printf("Employee Designation: %s\n",employeesdata[i-1].designation);
	printf("Employee Salary: %d\n",employeesdata[i-1].salary);
}



int main() {
	int n,i,choice;
	printf("Enter the number of employees: ");
	scanf("%d", &n);
	struct employee data[n];
	for(i=0;i<n;i++){
		printf ("\n----Enter the data for employee %d----\n",i+1);
		printf ("Enter employee ID: ");
		scanf(" %[^\n]",data[i].employeeid);
		printf ("Enter employee Name: ");
		scanf(" %[^\n]",data[i].name);
		printf ("Enter employee Designation: ");
		scanf(" %[^\n]",data[i].designation);
		printf ("Enter employee Salary: ");
		scanf("%d",&data[i].salary);
	}
	
	do{
		printf("\n--------------- M E N U ------------------\n");
		printf("1. Display Employee table\n");
		printf("2. Display details of Employee with highest salary\n");
		printf("3. Search an Employee\n");
		printf("4. Exit\n");
		scanf("%d",&choice);
		switch (choice){
			case 1: displayemployees(data,n);
			break;
			case 2: findhighestsalary(data,n);
			break;
			case 3: searchemployee(data,n);
			break;
			case 4: break;
			default: printf("Invalid input.");
			break;	
		}
	}while(choice!=4);
	return 0;
}

/*
Another function can be made to cater with 
the request of giving 10% bonus to employees
with salary less than a certain threshold.
*/
