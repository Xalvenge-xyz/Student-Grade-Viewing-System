#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_USERS 100
#define MAX_STUDENTS 100
#define STUDENT_FILE "students.csv"
#define USER_FILE "users.csv"

typedef struct {
    char username[50];
    char password[50];
    char name[30];
    char contact[15];
    int teacher_id;
    char last_modified[20];
} User;

typedef struct {
    char name[30];
    char contact[15];
    int age, grade;
    int bm, bd, by;
    int id;
    char last_modified[20];
} Student;

// Function
void adminAccount(), adminsector(), changeAdminPassword();
void usersAccount(), createAccount(), teacherUserAccount(), viewGrades();
void changeUserPassword(User *user);
void saveStudents(), loadStudents();
void saveUsers(), loadUsers();
void viewRecords(), viewStudentNames(), viewTeacherAccounts();
void getCurrentDateTime(char *datetime);

int authentication(const char *correctUser, const char *correctPass);
char adminpass[50] = "admin123";

User users[MAX_USERS];
Student students[MAX_STUDENTS];
int userCount = 0;
int studentCount = 0;
int next_teacher_id = 1001;
int next_student_id = 2001;


void getCurrentDateTime(char *datetime) {
    time_t now;
    time(&now);
    now += 8 * 3600; 
    struct tm *ph_time = gmtime(&now);
    strftime(datetime, 20, "%Y-%m-%d %H:%M:%S", ph_time);
}

void saveStudents() {
    FILE *file = fopen(STUDENT_FILE, "w");
    if (!file) {
        printf("Error opening file for saving student data!\n");
        return;
    }
    int i;
    fprintf(file, "ID,Name,Contact,Age,BirthMonth,BirthDay,BirthYear,Grade,LastModified\n");
    for (i = 0; i < studentCount; i++) {
        fprintf(file, "%d,%s,%s,%d,%d,%d,%d,%d,%s\n", 
               students[i].id, students[i].name, 
               students[i].contact, students[i].age, 
               students[i].bm, students[i].bd, 
               students[i].by, students[i].grade,
               students[i].last_modified);
    }
    fclose(file);
}

void loadStudents() {
    FILE *file = fopen(STUDENT_FILE, "r");
    if (!file) {
        printf("No previous student data found. Starting fresh.\n");
        return;
    }
    char buffer[256];
    fgets(buffer, sizeof(buffer), file);
    while (fgets(buffer, sizeof(buffer), file)) {
        Student temp;
        if (sscanf(buffer, "%d,%29[^,],%14[^,],%d,%d,%d,%d,%d,%19[^\n]", 
                  &temp.id, temp.name, temp.contact, &temp.age, 
                  &temp.bm, &temp.bd, &temp.by, &temp.grade, temp.last_modified) == 9) {

            int duplicate = 0;
            int i;
            for (i = 0; i < studentCount; i++) {
                if (students[i].id == temp.id) {
                    duplicate = 1;
                    break;
                }
            }
            if (!duplicate) {
                students[studentCount++] = temp;
                if (temp.id >= next_student_id) {
                    next_student_id = temp.id + 1;
                }
            }
        }
    }
    fclose(file);
}

void saveUsers() {
    FILE *file = fopen(USER_FILE, "w");
    if (!file) {
        printf("Error opening file for saving user data!\n");
        return;
    }
    int i;
    fprintf(file, "TeacherID,Username,Password,Name,Contact,LastModified\n");
    for (i = 0; i < userCount; i++) {
        fprintf(file, "%d,%s,%s,%s,%s,%s\n", 
               users[i].teacher_id, users[i].username, 
               users[i].password, users[i].name, 
               users[i].contact, users[i].last_modified);
    }
    fclose(file);
}

void loadUsers() {
    FILE *file = fopen(USER_FILE, "r");
    if (!file) {
        printf("No previous user data found. Starting fresh.\n");
        return;
    }
    char buffer[256];
    fgets(buffer, sizeof(buffer), file);
    while (fgets(buffer, sizeof(buffer), file)) {
        User temp;
        if (sscanf(buffer, "%d,%49[^,],%49[^,],%29[^,],%14[^,],%19[^\n]", 
                  &temp.teacher_id, temp.username, temp.password, 
                  temp.name, temp.contact, temp.last_modified) == 6) {
            users[userCount++] = temp;
            if (temp.teacher_id >= next_teacher_id) {
                next_teacher_id = temp.teacher_id + 1;
            }
        }
    }
    fclose(file);
}

void viewRecords() {
    int x;
    printf("\n%-5s | %-15s | %-15s | %-3s | %-10s | %-5s | %-19s\n",
           "ID", "Name", "Contact", "Age", "Birthdate", "Grade", "Last Modified");
    printf("----------------------------------------------------------------------------\n");
    for (x = 0; x < studentCount; x++) {
        printf("%-5d | %-15s | %-15s | %-3d | %02d/%02d/%-4d | %-5d | %-19s\n",
               students[x].id, students[x].name, students[x].contact, 
               students[x].age, students[x].bm, students[x].bd, students[x].by,
               students[x].grade, students[x].last_modified);
    }
}

void viewGrades() {
    int x;
    printf("\n%-5s | %-15s | %-6s | %-19s\n", "ID", "Name", "Grade", "Last Modified");
    printf("-------------------------------------------------\n");
    for (x = 0; x < studentCount; x++) {
        if (students[x].id > 0) {
            printf("%-5d | %-15s | %-6d | %-19s\n",
                   students[x].id, students[x].name, students[x].grade, students[x].last_modified);
        }
    }
}

void viewStudentNames() {
    int x;
    printf("\n%-5s | %-15s | %-19s\n", "ID", "Name", "Last Modified");
    printf("--------------------------------------\n");
    for (x = 0; x < studentCount; x++) {
        if (students[x].id > 0) {
            printf("%-5d | %-15s | %-19s\n", 
                  students[x].id, students[x].name, students[x].last_modified);
        }
    }
}

void viewTeacherAccounts() {
    int x;
    printf("\n%-10s | %-15s | %-15s | %-15s | %-19s\n", 
           "TeacherID", "Username", "Name", "Contact", "Last Modified");
    printf("-------------------------------------------------------------------------\n");
    for (x = 0; x < userCount; x++) {
        printf("%-10d | %-15s | %-15s | %-15s | %-19s\n", 
               users[x].teacher_id, users[x].username, 
               users[x].name, users[x].contact, users[x].last_modified);
    }
}

int main() {
    int option;
    loadStudents();
    loadUsers();
    
    while (1) {
        system("cls");  
        printf("\n====================================\n");
        printf("|   STUDENT GRADE VIEWING SYSTEM   |\n");
        printf("====================================\n\n");
        printf("====================================\n");
        printf("|  Select Account User to Log In   |\n");
        printf("====================================\n");
        printf("|                                  |\n");
        printf("|  1. Admin Account                |\n");
        printf("|  2. Teacher Account              |\n");
        printf("|  3. Create Teacher Account       |\n");
        printf("|  4. Exit                         |\n");
        printf("|                                  |\n");
        printf("====================================\n");
        
        printf("\nSelect Option: ");
        while (scanf("%d", &option) != 1 || option < 1 || option > 4) {
            printf("Invalid input! Please enter a number between 1 and 4: ");
            while(getchar() != '\n');
        }
        
        switch (option) {
            case 1:
                adminAccount();
                break;
            case 2:
                usersAccount();
                break;
            case 3:
                createAccount();
                break;
            case 4:
                printf("\nThis program will exit now.");
                exit(0);
        }
        
        printf("\nPress any key to continue...");
        getchar();
        getchar();
    }
    
    return 0;
}

int authentication(const char *correctUser, const char *correctPass) {
    char username[50], password[50];
    int attempts = 0;
    
    while (attempts < 3) {
        system("cls");
        
        printf("\n======================================\n");
        printf("|      Login your Admin account      |\n");
        printf("======================================\n\n");

        printf("\nEnter Username: ");
        scanf("%49s", username);
        printf("\nEnter Password: ");
        scanf("%49s", password);
        printf("======================================\n\n");

        if (strcmp(username, correctUser) == 0 && strcmp(password, correctPass) == 0) {
            return 1;
        }
        
        attempts++;
        printf("\nInvalid credentials. Attempts left: %d\n", 3 - attempts);
        if (attempts < 3) {
            printf("Press any key to try again...");
            getchar();
            getchar();
        }
    }
    return 0;
}

void changeUserPassword(User *user) {
    char newPassword[50];
    printf("\nEnter new password: ");
    scanf("%49s", newPassword);
    strcpy(user->password, newPassword);
    getCurrentDateTime(user->last_modified);
    printf("\nPassword changed successfully!\n");
    saveUsers();
    teacherUserAccount();
}

void changeAdminPassword() {
    char newPassword[50];
    printf("\nEnter new password: ");
    scanf("%49s", newPassword);
    strcpy(adminpass, newPassword);
    printf("\nAdmin password changed successfully!");
    saveUsers();
    adminsector();
}

void createAccount() {
    if (userCount >= MAX_USERS) {
        printf("\nUser limit reached. Cannot create more accounts.");
        return;
    }
    
    char newUser[50], newPass[50];

    printf("\nCreate Teacher Account!");
    printf("\nCreate Username: ");
    scanf("%49s", newUser);
    printf("\nCreate Password: ");
    scanf("%49s", newPass);
    
    strcpy(users[userCount].username, newUser);
    strcpy(users[userCount].password, newPass);
    users[userCount].teacher_id = next_teacher_id++;

    printf("Enter Teacher Name: ");
    scanf("%29s", users[userCount].name);
    printf("Enter Teacher Contact (11 digits): ");
    scanf("%14s", users[userCount].contact);
    while (strlen(users[userCount].contact) != 11) {
        printf("Invalid Contact! Enter exactly 11 digits: ");
        scanf("%14s", users[userCount].contact);
    }
    
    getCurrentDateTime(users[userCount].last_modified);
    userCount++;
    saveUsers();
    printf("\nTeacher account '%s' created successfully with ID %d!", 
           users[userCount - 1].username, users[userCount - 1].teacher_id);
}

void adminAccount() {
    if (authentication("admin", adminpass)) {
        adminsector();
    } else {
        printf("\n\nInvalid credentials. Access denied.");
        printf("\nPress any key to continue...");
        getchar();
        getchar();
    }
}

void usersAccount() {
    char username[50], password[50];
    int i;

    printf("\nEnter Username: ");
    scanf("%49s", username);
    printf("\nEnter Password: ");
    scanf("%49s", password);

    for (i = 0; i < userCount; i++) {
        if (strcmp(username, users[i].username) == 0 && strcmp(password, users[i].password) == 0) {
            teacherUserAccount();
            return;
        }
    }
    printf("\nInvalid credentials. Access denied.");
    printf("\nPress any key to continue...");
    getchar();
    getchar();
}

void adminsector() {
    int option, toupdate, todelete, x, j;
    int found = 0;
    char confirm;

    do {
        system("cls");
        printf("====================================\n");
        printf("|             ADMIN PANEL          |\n");
        printf("====================================\n\n");
        printf("====================================\n");
        printf("|                                  |\n");
        printf("|  1. Add Student                  |\n");
        printf("|  2. View Student                 |\n");
        printf("|  3. Update Student               |\n");
        printf("|  4. View Grades                  |\n");
        printf("|  5. Remove Student               |\n");
        printf("|  6. View Teacher Accounts        |\n");
        printf("|  7. Remove Teacher Account       |\n");
        printf("|  8. Change Password              |\n");
        printf("|  9. Logout                       |\n");
        printf("|                                  |\n");
        printf("====================================\n");
        
        printf("\nSelect Option: ");
        while (scanf("%d", &option) != 1 || option < 1 || option > 9) {
            printf("Invalid input! Please enter a number between 1 and 9: ");
            while(getchar() != '\n');
        }

        switch (option) {
            case 1: {
                Student newStudent;
                newStudent.id = next_student_id++;
                
                printf("Enter Student Name: ");
                scanf("%29s", newStudent.name);
                
                printf("Enter Student Age: ");
                while (scanf("%d", &newStudent.age) != 1 || newStudent.age < 1 || newStudent.age > 120) {
                    printf("Invalid age! Enter between 1 and 120: ");
                    while(getchar() != '\n');
                }
                
                printf("Enter Student Contact (11 digits): ");
                scanf("%14s", newStudent.contact);
                while (strlen(newStudent.contact) != 11) {
                    printf("Invalid Contact! Enter exactly 11 digits: ");
                    scanf("%14s", newStudent.contact);
                }
                
                do {
                    printf("Enter Student Birthdate (MM DD YYYY): ");
                    if (scanf("%d %d %d", &newStudent.bm, &newStudent.bd, &newStudent.by) != 3) {
                        printf("Invalid input! Please enter in MM DD YYYY format.\n");
                        while(getchar() != '\n');
                        continue;
                    }
                    if (newStudent.bm < 1 || newStudent.bm > 12) {
                       printf("Invalid month! Must be between 1 and 12.\n");
                    } else if (newStudent.bd < 1 || newStudent.bd > 31) {
                       printf("Invalid day! Must be between 1 and 31.\n");
                    } else if (newStudent.by < 1900 || newStudent.by > 2024) {
                       printf("Invalid year! Enter a realistic year (1900-2024).\n");
                    } else {
                        break;
                    }
                    while(getchar() != '\n');
                } while (1);
                
                getCurrentDateTime(newStudent.last_modified);
                students[studentCount++] = newStudent;
                saveStudents();
                printf("\nStudent added successfully!\n");
                break;
            }
            case 2:
                viewRecords();
                break;
            case 3:
                viewRecords();
                
                printf("\n\nEnter ID to update: ");
                while (scanf("%d", &toupdate) != 1 || toupdate < 2001 || toupdate >= next_student_id) {
                    printf("Invalid ID! Enter a valid student ID: ");
                    while(getchar() != '\n');
                }
                
                found = 0;
                for(x = 0; x < studentCount; x++){
                    if(students[x].id == toupdate){
                        printf("Enter new Name: ");
                        scanf("%29s", students[x].name);
                        printf("Enter new Contact: ");
                        scanf("%14s", students[x].contact);
                        
                        printf("Enter new Age: ");
                        while (scanf("%d", &students[x].age) != 1 || students[x].age < 1 || students[x].age > 120) {
                            printf("Invalid age! Enter between 1 and 120: ");
                            while(getchar() != '\n');
                        }
                        
                        getCurrentDateTime(students[x].last_modified);
                        found = 1;
                        saveStudents();
                        printf("\nStudent details updated successfully!\n");
                        break;
                    }
                }
                
                if(!found){
                    printf("\nID NOT FOUND!");
                }                
                break;
            case 4:
                viewGrades();
                break;
            case 5:
                viewRecords();

                printf("\n\nEnter ID to delete: ");
                while (scanf("%d", &todelete) != 1 || todelete < 2001 || todelete >= next_student_id) {
                    printf("Invalid ID! Enter a valid student ID: ");
                    while(getchar() != '\n');
                }
                
                found = 0;
                for(x = 0; x < studentCount; x++){
                    if(students[x].id == todelete){
                        printf("\nAre you sure you want to delete student %s (ID: %d)? (y/n): ", 
                              students[x].name, students[x].id);
                        scanf(" %c", &confirm);
                        if(confirm == 'y' || confirm == 'Y') {
                            for (j = x; j < studentCount - 1; j++) {
                                students[j] = students[j + 1];
                            }
                            studentCount--;
                            found = 1;
                            saveStudents();
                            printf("\nStudent deleted successfully!\n");
                        } else {
                            printf("\nDeletion cancelled.\n");
                        }
                        break;
                    }
                }

                if(!found){
                    printf("\nID NOT FOUND!");
                }
                break;
            case 6:
                system("cls");
                printf("\n================ TEACHER ACCOUNTS ================\n");
                if (userCount == 0) {
                    printf("\nNo teacher accounts found!\n");
                } else {
                    viewTeacherAccounts();
                }
                break;
            case 7:
                system("cls");
                if (userCount == 0) {
                    printf("\nNo teacher accounts to delete!\n");
                    break;
                }
                
                viewTeacherAccounts();
                printf("\n\nEnter Teacher ID to delete: ");
                while (scanf("%d", &todelete) != 1 || todelete < 1001 || todelete >= next_teacher_id) {
                    printf("Invalid ID! Enter a valid teacher ID: ");
                    while(getchar() != '\n');
                }
                
                found = 0;
                for(x = 0; x < userCount; x++) {
                    if(users[x].teacher_id == todelete) {
                        printf("\nTeacher Account Details:\n");
                        printf("ID: %d\n", users[x].teacher_id);
                        printf("Username: %s\n", users[x].username);
                        printf("Name: %s\n", users[x].name);
                        printf("Contact: %s\n", users[x].contact);
                        printf("Last Modified: %s\n", users[x].last_modified);
                        
                        printf("\nAre you sure you want to delete this account? (y/n): ");
                        scanf(" %c", &confirm);
                        
                        if(confirm == 'y' || confirm == 'Y') {
                            for (j = x; j < userCount - 1; j++) {
                                users[j] = users[j + 1];
                            }
                            userCount--;
                            saveUsers();
                            printf("\nTeacher account deleted successfully!\n");
                        } else {
                            printf("\nDeletion cancelled.\n");
                        }
                        found = 1;
                        break;
                    }
                }

                if(!found) {
                    printf("\nTeacher ID not found!\n");
                }
                break;
            case 8:
                changeAdminPassword();
                break;
            case 9:
                printf("\nLogging out...\n");
                return;
        }

        printf("\nPress any key to continue...");
        getchar();
        getchar();
    } while (1);
}

void teacherUserAccount() {
    int option, i, j;
    char username[50];
    int found;

    do {
        system("cls");
        printf("====================================\n");
        printf("|           TEACHER PANEL          |\n");
        printf("====================================\n");
        printf("|                                  |\n");
        printf("|  1. View Student List            |\n");
        printf("|  2. Input Grade                  |\n");
        printf("|  3. Change Password              |\n");
        printf("|  4. Delete Account               |\n");
        printf("|  5. Logout                       |\n");
        printf("|                                  |\n");
        printf("====================================\n");

        printf("\n\nSelect an option: ");
        while (scanf("%d", &option) != 1 || option < 1 || option > 5) {
            printf("Invalid input! Please enter a number between 1 and 5: ");
            while(getchar() != '\n');
        }
        
        switch (option) {
            case 1:
                viewRecords();
                break;
            case 2:
                viewStudentNames();
                printf("\n\nEnter Student ID to input grade: ");
                int studentID;
                while (scanf("%d", &studentID) != 1 || studentID < 2001 || studentID >= next_student_id) {
                    printf("Invalid ID! Enter a valid student ID: ");
                    while(getchar() != '\n');
                }
                
                found = 0;
                for (i = 0; i < studentCount; i++) {
                    if (students[i].id == studentID) {
                        printf("Enter new Grade (0-100): ");
                        while (scanf("%d", &students[i].grade) != 1 || students[i].grade < 0 || students[i].grade > 100) {
                            printf("Invalid grade! Enter between 0 and 100: ");
                            while(getchar() != '\n');
                        }
                        getCurrentDateTime(students[i].last_modified);
                        found = 1;
                        saveStudents();
                        printf("\nGrade updated successfully!\n");
                        break;
                    }
                }

                if (!found) {
                    printf("\nStudent ID not found!\n");
                }
                break;
            case 3:
                printf("\nEnter your username to verify identity: ");
                scanf("%49s", username);

                found = 0;
                for (j = 0; j < userCount; j++) {
                    if (strcmp(users[j].username, username) == 0) {
                        changeUserPassword(&users[j]);
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("\nUsername not found!\n");
                }
                break;
            case 4:
                printf("\nEnter your username to confirm account deletion: ");
                scanf("%49s", username);

                found = 0;
                int k;
                for (j = 0; j < userCount; j++) {
                    if (strcmp(users[j].username, username) == 0) {
                        char confirm;
                        printf("\nAre you sure you want to delete your account? (y/n): ");
                        scanf(" %c", &confirm);
                        if (confirm == 'y' || confirm == 'Y') {
                            for (k = j; k < userCount - 1; k++) {
                                users[k] = users[k + 1];
                            }
                            userCount--;
                            saveUsers();
                            printf("\nAccount deleted successfully!\n");
                            return;
                        } else {
                            printf("\nAccount deletion cancelled.\n");
                        }
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    printf("\nUsername not found!\n");
                }
                break;
            case 5:
                printf("\nLogging out...\n");
                return;
        }

        printf("\nPress any key to continue...");
        getchar();
        getchar();
    } while (1);
}
