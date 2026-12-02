#include "variables.h"

void gotoxy (int x, int y)
{
        coord.X = x; coord.Y = y; // X and Y coordinates
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void returnfunc()
{
	printf(" \nPress ENTER to return to main menu");
    a:
        if(getch()==13) //allow only use of enter
            mainmenu();
        else
        goto a;
}

void get_password(char* pass, size_t capacity)
{
    int i=0;
    if(capacity == 0)
        return;
    pass[0] = '\0';
     while(1)
    {
            int key=getch();
            if(key==13){break;}
            else if(key==8)
            {
                if(i!=0) {
                printf("\b \b");
                i--;
                pass[i]='\0';
                } else {printf("\a");}
            }
            else if(i < (int)capacity - 1)
            {
                printf("*");
                pass[i] = (char)key;
                i++;
                pass[i]='\0';
            }
     }
}



void creditNclose(){
    system("cls");
    gotoxy(16,3);
    printf("Programmer....");
    gotoxy(16,6);
    printf("Bibek Subedi");
    gotoxy(16,8);
    printf("E-mail:subedi_bibek@yahoo.co.in");
    gotoxy(16,10);
    printf("Department of Computer Enginnering");
    gotoxy(16,11);
    printf("Tribhuvan University, Nepal");
    gotoxy(10,17);
    printf("Exiting in 3 second...........>");
    Sleep(3000);
    exit(0);
}

void t(void) //for time
{
    time_t t;
    time(&t);
    printf("Date and time:%s\n",ctime(&t));
}

int adminsignup(void){
    char temp[sizeof(password)];
    login = fopen("password.dat","wb");
    if(login == NULL){
        printf("Unable to create password.dat\n");
        return 0;
    }
    gotoxy(10,10);
    printf("Enter password: ");
    get_password(password,sizeof(password));
    gotoxy(10,11);
    printf("Re Enter Password: ");
    get_password(temp,sizeof(temp));
    while(strcmp(password,temp)!=0){
        gotoxy(10,10);
        printf("Password did not matched! Enter again");
        gotoxy(10,11);
        printf("Enter password: ");
        get_password(password,sizeof(password));
        gotoxy(10,12);
        printf("Re Enter Password: ");
        get_password(temp,sizeof(temp));
        system("cls");
    }
    if(fwrite(&password,sizeof(password),1,login)!=1){
        printf("Unable to save administrator password.\n");
        fclose(login);
        return 0;
    }
    fclose(login);
    return 1;
}

int adminsignin(void){
    char temp[sizeof(password)];
    login = fopen("password.dat","rb");
    if(login == NULL){
        printf("Unable to open password.dat\n");
        return 0;
    }
    gotoxy(10,10);
    printf("Enter password: ");
    get_password(temp,sizeof(temp));
    if(fread(&password, sizeof(password),1,login)!=1 ||
       memchr(password,'\0',sizeof(password)) == NULL){
        fclose(login);
        printf("Invalid password database. Remove or restore password.dat to continue.\n");
        return 0;
    }
    while(strcmp(temp,password)!=0){
        system("cls");
        gotoxy(10,10);
        printf("Password did not match! ");
        printf("Enter Again: ");
        get_password(temp,sizeof(temp));
    }
    fclose(login);
    gotoxy(10,11);
    printf("Password Match");
    gotoxy(10,12);
    printf("Press any key...");
    getch();
    return 1;
}

void add_window(){
    gotoxy(20,5);
	printf("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2SELECT CATEGOIES\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");
	gotoxy(20,7);
	printf("\xDB\xDB\xDB\xDB\xB2 1. Computer");
	gotoxy(20,9);
	printf("\xDB\xDB\xDB\xDB\xB2 2. Electronics");
	gotoxy(20,11);
	printf("\xDB\xDB\xDB\xDB\xB2 3. Electrical");
	gotoxy(20,13);
	printf("\xDB\xDB\xDB\xDB\xB2 4. Civil");
	gotoxy(20,15);
	printf("\xDB\xDB\xDB\xDB\xB2 5. Mechanical");
	gotoxy(20,17);
	printf("\xDB\xDB\xDB\xDB\xB2 6. Architecture");
	gotoxy(20,19);
	printf("\xDB\xDB\xDB\xDB\xB2 7. Back to main menu");
	gotoxy(20,21);
	printf("\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2\xB2");

}

int change_password(){
    system("cls");
    FILE *login;
    char old_pass[sizeof(password)], new_pass[sizeof(password)];
    gotoxy(10,10);
    printf("Enter Old password: ");
    get_password(old_pass,sizeof(old_pass));
    gotoxy(10,11);
    printf("Enter New password: ");
    get_password(new_pass,sizeof(new_pass));
    login = fopen("password.dat","rb+");
    if(login == NULL){
        gotoxy(10,12);
        printf("Unable to open password database.");
        return 0;
    }
    while(fread(&password,sizeof(password),1,login)==1){
        if(strcmp(old_pass,password)==0){
            strcpy(password,new_pass);
            fseek(login,-sizeof(password),SEEK_CUR);
            fwrite(&password,sizeof(password),1,login);
            fclose(login);
            gotoxy(10,12);
            printf("Password sucessfully changed! ");
            return 1;
        }else{
            gotoxy(10,12);
            printf("Password changing process failed!");
            fclose(login);
            return 0;
        }
    }
    fclose(login);
    gotoxy(10,12);
    printf("Password changing process failed!");
    return 0;
}
