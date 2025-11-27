#include<stdio.h>
#include<string.h>
#include<limits.h>

struct student {
    char name[50];
    int rollnumber;
    int marks[3];
    char grade[3];
    float percent;
};



void initialize_student(struct student *s, char x[], int y, int z[]) {
    strcpy(s->name, x);
    s->rollnumber = y;  

    int total_marks = 0;
    for (int i = 0; i < 3; i++) {
        s->marks[i] = z[i];  
        total_marks += z[i];
    }

   
    s->percent = (total_marks / 300.0) * 100;

    if (s->percent >= 90) {
        strcpy(s->grade, "A+");
    } else if (s->percent >= 80) {
        strcpy(s->grade, "A");
    } else if (s->percent >= 70) {
        strcpy(s->grade, "B+");
    } else if (s->percent >= 60) {
        strcpy(s->grade, "B");
    } else if (s->percent >= 50) {
        strcpy(s->grade, "C");
    } else {
        strcpy(s->grade, "F");
    }
}
void find_student_rollnumber(struct student class1[], int n,int temp){
for(int i=0;i<n;i++){
if(class1[i].rollnumber==temp){
printf("STUDENT NAME: %s || ROLL NUMBER: %d || PERCENTAGE: %.2f || GRADE: %s\n",class1[i].name,class1[i].rollnumber,class1[i].percent,class1[i].grade);
for(int j=0;j<3;j++){
printf("MARKS IN SUBJECT %d:  %d\n",j+1,class1[i].marks[j]);
}
return;
}
}
printf("NO STUDENT FOUND\n");
return ;
}


void find_student_name(struct student class1[], int n,char name[50]){
for(int i=0;i<n;i++){
if(strcmp(class1[i].name, name)==0){
printf("STUDENT NAME: %s || ROLL NUMBER: %d || PERCENTAGE: %.2f || GRADE: %s\n",class1[i].name,class1[i].rollnumber,class1[i].percent,class1[i].grade);
for(int j=0;j<3;j++){
printf("MARKS IN SUBJECT %d:  %d\n",j+1,class1[i].marks[j]);
}
return;
}
}
printf("NO STUDENT FOUND\n");
return ;
}

void class_avg(struct student class1[],int n){
float temp=0;
for(int i=0;i<n;i++){
temp+=class1[i].percent;
}
float class_av=temp/n;
printf("CLASS AVERAGE %.2f\n",class_av);
printf("STUDENT BELOW AND ABOVE CLASS AVERAGE\n");
for(int i=0;i<n;i++){
if(class1[i].percent>=class_av){
printf("%s (ABOVE)\n",class1[i].name);
}else{
printf("%s (BELOW)\n",class1[i].name);

}
}


return;
}

void display_rank(struct student class1[], int n){
printf("HIGHEST PERCENTAGES IN CLASS\n");
for(int i=0;i<n;i++){
int index=-1;
float  maxi=-1.0;
for(int j=0;j<n;j++){
if(class1[j].percent>maxi){
maxi=class1[j].percent;
index=j;
}
}

printf("%d: %s with percentage: %.2f\n",i+1,class1[index].name,class1[index].percent);
class1[index].percent=-1.0;
}
}

int main(){
int n;
printf("ENTER THE NUMBER OF STUDENT IN THE CLASS: ");
scanf("%d",&n);


struct student class1[n];

for(int i=0;i<n;i++){
char x[50];
int y;
int z[3];
printf("ENTER THE NAME OF %d STUDENT: ",i+1);
scanf("%s",x);

printf("ENTER THE ROLL NUMBER OF %d STUDENT: ",i+1);
scanf("%d",&y);
printf("ENTER THE MARKS OF %d SUBJECT\n",i+1);
for(int j=0;j<3;j++){
do{
printf("ENTER THE MARKS OF SUBJECT %d: ",j+1);
scanf("%d",&z[j]);
if(z[j]<0 || z[j]>100){
printf("ENTER A VALID RANGE(0-100)\n");
}else break;
}while(1);
printf("\n");
}
initialize_student(&class1[i],x,y,z);
}

  int choice;
    do {
        printf("\nMENU:\n");
        printf("1. Find Student by Roll Number\n");
        printf("2. Find Student by Name\n");
        printf("3. Calculate Class Average and Display Students Above/Below Average\n");
        printf("4. Display Students Ranked by Highest Percentage\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: {
                int roll;
                printf("Enter the Roll Number to search: ");
                scanf("%d", &roll);
                find_student_rollnumber(class1, n, roll);
                break;
            }
            case 2: {
                char name[50];
                printf("Enter the Name to search: ");
                scanf("%s", name);
                find_student_name(class1, n, name);
                break;
            }
            case 3:
                class_avg(class1, n);
                break;
            case 4:
                display_rank(class1, n);
                break;
            case 0:
                printf("Exiting the program.\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 0);

    return 0;

}