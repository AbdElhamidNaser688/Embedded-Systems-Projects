/*
 * project_one.h
 *
 *  Created on: Aug 16, 2024
 *      Author: Hamed
 */

#ifndef PROJECT_ONE_H_
#define PROJECT_ONE_H_

struct student
{
	int id;
	char name[50];
	int age;
	float gpa;
};

struct node
{
	struct student data;
	struct node *next;
};


void addStudent(const struct student *const ptr);
void displayStudents(void);
void searchStudentByID(int id);
void updateStudent(int id);
void deleteStudent(int id);
float calculateAverageGPA(void);
void searchHighestGPA(void);
int Check_ID_Reservation(int id_repeted);


struct node *head = NULL;






#endif /* PROJECT_ONE_H_ */
