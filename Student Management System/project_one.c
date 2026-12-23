/*
 ==========================================================================================================================
 Name        : Project_One.c
 Author      : Abd El-Hamid Nasser Abd El-Hamid Mohammed
 Date        : 8/9/2024
 Description :
 =========================================================================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include "project_one.h"



int main(void)
{
	setvbuf(stdout,NULL,_IONBF,0);
	setvbuf(stderr,NULL,_IONBF,0);
	struct student data;

	int choice = 0 ;   // variable From 1 : 8 To Choose Different Choose Of Switch Loop
	int id =0 ;        //
	float Avg = 0;
	int i;
                              /* Available choices You Can Choose It*/
	do
	{
		printf("1. Add Student \n");
		printf("2. Display Students \n");
		printf("3. Search Student By ID \n");
		printf("4. Update Student Information\n");
		printf("5. Delete Student \n");
		printf("6. Calculate Average GPA \n");
		printf("7. Search For Student With Highest GPA \n");
		printf("8. Exit \n");
		printf("Enter Choice:");
		fflush(stdout);
		scanf("%d",&choice);



	switch (choice)
	{
	case 1:          /*Case One To Add New Student into New Node And Take Data From User*/
		do
		{
		printf("Enter ID: ");
		fflush(stdout);
		scanf("%d", &data.id);
		printf("Enter Name: ");
		fflush(stdout);
		scanf("%s",data.name);
		printf("Enter Age: ");
		fflush(stdout);
		scanf("%d",&data.age);
		printf("Enter Gpa: ");
		fflush(stdout);
		scanf("%f", &data.gpa);


				if(Check_ID_Reservation(data.id))     /*Function To Check If ID Reserved Or Not */
				{
					printf("-----------------------------------------------------\n");
					printf("ID %d Has Already Taken !!! Please Select Another ID\n",data.id);
					printf("-----------------------------------------------------\n");
				}
				else
				{
					break;
				}

			}while(1);


		addStudent(&data);
		printf("-----------------------------------------------------\n");
		break;

	case 2:                  /*Case 2 Function To Display All Student Data*/
		displayStudents();
		printf("-----------------------------------------------------\n");
		break;
	case 3:      /* Case 3 Search About Student From Its ID If Exist It Will Print Its Data If Not It Will return this ID Not Found In The List */
		printf("Enter ID:");
		fflush(stdout);
		scanf("%d",&id);
		searchStudentByID(id);
		printf("-----------------------------------------------------\n");
		break;
	case 4:            /* Case 4 Update Student Data From Its ID It Will  Ask You To Enter ID If Exist It Will Ask You To Enter New Data If Not Exist It Will Return This ID Not Found*/
		printf("Enter Student ID To Update Its Informations:");
		fflush(stdout);
		scanf("%d",&id);
		updateStudent(id);
		printf("-----------------------------------------------------\n");
		break;
	case 5:       /* Case 5 Is To Delete Student Information From Its ID It Will Ask You To Enter Id
	                 If Exist IT Will Return The Student Information Deleted Successfully If Not Exist
	                  It will Return Not Found ID*/

		printf("Enter Student ID To Delete Its Informations:");
		fflush(stdout);
		scanf("%d",&id);
		deleteStudent(id);
		printf("-----------------------------------------------------\n");
		break;
	case 6:              /* Case 6 Function To Calculate Average GPA For All Students */
		Avg = calculateAverageGPA();
		printf("Average GPA = %f\n",Avg);
		printf("-----------------------------------------------------\n");
		break;
	case 7:

		/* Function To Search About Student Who Get The Highest GpA*/

		searchHighestGPA();
		printf("\n-----------------------------------------------------\n");
		break;
	case 8:            /*Exiting From The Program*/
		printf("Exiting");
		for(i=0 ;i<10;i++)
		{
			printf(".");
			Sleep(400);
		}
		printf("\n");
		break;
	default:           /*When User Enter Choice Greater Than 8 It Will Return Unavailable Choice !!!!*/
		printf("Not Available Choice !!!\n");
		printf("Please Try Again.\n");

	}

	}while(choice != 8);








	return 0;
}

/*
void addStudent(const struct student *const ptr)
{


}
*/

void displayStudents(void)
{
	struct node *ptr = head;

	if(ptr == NULL)
	{
		printf("The List Is Empty !!!\n");
		return;
	}

	while(ptr != NULL)
	{
		fflush(stdout);
		printf("[ ID: %d   ,Name: %s		,Age: %d   ,GPA: %0.2f   ]\n",ptr->data.id,ptr->data.name,ptr->data.age,ptr->data.gpa);
		fflush(stdout);

		ptr = ptr ->next;
	}

}





void addStudent(const struct student *const ptr)
{
	struct node *link = (struct node *) malloc(sizeof(struct node));
	struct node *current = NULL;



	if(link == NULL)
	{
		printf("Allocation Failed !!!\n");
		return;
	}
	link->next = NULL;
	link->data = *ptr;




	if(head == NULL)
	{
		head = link;
		return;
	}

	current = head;

		while(current ->next != NULL)
		{
			current = current->next;
		}
		current->next = link;

}


int Check_ID_Reservation(int id_repeted)
{
	struct node *ptr = head;



	while(ptr != NULL)
	{
		if((ptr ->data.id) == (id_repeted) )
					{

						return 1;

					}
					ptr = ptr->next;

	}

	return 0;



}

                                    /* This Function Search About Student From Its ID  */

void searchStudentByID(int id)
{
	struct node *ptr = head;
	while(ptr != NULL)
	{
		if((ptr ->data.id) == id)
		{
			   printf("[ ID: %d   ,Name: %s	,Age: %d   ,GPA: %0.2f   ]\n",ptr->data.id,ptr->data.name,ptr->data.age,ptr->data.gpa);
			   return;
		}
		 ptr =ptr->next;

	}

	 printf("Student With ID %d Not Found In The List !!!\n",id);

}


void updateStudent(int id)
{
	struct node *ptr = head;

	while(ptr != NULL)
	{
		if(ptr ->data.id == id)
		{
			ptr->data.id = id;
			printf("Enter New Details For Student With ID %d:",id);
			printf("\nEnter New Name: ");
			fflush(stdout);
			scanf("%s",ptr->data.name);
			printf("Enter New Age: ");
			scanf("%d", &(ptr->data.age));
			printf("Enter New Gpa: ");
			scanf("%f", &(ptr->data.gpa));
			printf("Student Details Updated Successfully.\n");
			return;
		}
		ptr = ptr->next;
	}
	printf("Student With ID %d Not Found In The List\n",id);


}


void deleteStudent(int id)
{
	struct node *ptr = head;
	struct node *current = NULL;
	struct node *prev = NULL;
	struct node *Remove = NULL;


	if(ptr == NULL)
	{
		printf("List Is Empty !!!\n");
		return;

	}
	if(ptr ->data.id == id)
	{
		Remove = ptr;
		ptr =ptr->next;
		free(Remove);
		printf("Student With ID %d Deleted Successfully \n",id);
		return;
	}
	current = ptr->next;
	prev = ptr;
	while(current != NULL)
	{
		if(current ->data.id == id)
		{
			Remove = current;
			prev->next= current ->next;
			free(Remove);
			printf("Student With ID %d Deleted Successfully \n",id);
			return;

		}
		prev = current;
		current = current ->next;
	}
	printf("Student With ID %d Not Found In The List !!!\n",id);
}


float calculateAverageGPA(void)
{
	struct node *ptr = head;
	float sum = 0;
	int count = 0;
	while(ptr != NULL)
	{
		sum+=(ptr->data.gpa);
		count++;
		ptr = ptr->next;
	}
	if(count == 0)
	{
		printf("The List Is Empty !!!\n");
		return 0.0;

	}
	return sum/count;
}



void searchHighestGPA(void)
{
	struct node *ptr = head;
	float Max_gpa = 0;
	while(ptr != NULL)
	{
		if(ptr->data.gpa > Max_gpa)
		{
			Max_gpa = ptr->data.gpa;
		}
		ptr = ptr->next;
	}
	ptr = head;


	while(ptr != NULL)
	{
		if(ptr ->data.gpa == Max_gpa)
		{
			   printf("Student With The Highest GPA:\n");
			   printf("[ ID: %d   ,Name: %s	,Age: %d   ,GPA: %0.2f   ]\n",ptr->data.id,ptr->data.name,ptr->data.age,ptr->data.gpa);
			   return;
		}
		ptr = ptr->next;
	}
}




