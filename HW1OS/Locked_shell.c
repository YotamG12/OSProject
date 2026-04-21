#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int commandveriffecation(char* comnand);
void Makedirector();
void tempfile(char* path);
void Error(char* msg);
void Error(char* msg) {
    perror(msg);
    exit(1);
}
int main(int argc, char* argv[]) {
    char Userinput[256];
    int check;
    Makedirector();
    while (strcmp(Userinput, "exit") != 0) {
        fprintf(stdout, "LockedShell>");
        fgets(Userinput, 256, stdin);
        Userinput[strlen(Userinput) - 1] = '\0';
        commandveriffecation(Userinput);
    }

}
int commandveriffecation(char* comnand) {
    int i, j = 0, count = 0, check;
    char Word[256];
    char Warr[3][256];
    pid_t pid;
    for (i = 0; i < strlen(comnand) + 1; i++) {
        if (count < 3) {
            if (comnand[i] != ' ' && comnand[i] != '\0' && comnand[i] != '\n') {

                Word[j++] = comnand[i];

            }
            else
            {
                Word[j] = '\0';
                strcpy(Warr[count++], Word);
                j = 0;

            }
        }
        else {
            fprintf(stdout, "Not supported\n");
            return 0;
        }
    }
    if (count >= 1)
    {
        if (strcmp(Warr[0], "LoginStudent") == 0)
        {


            pid = fork();
            if (pid == 0)
                execl("LoginStudent", Warr[1], Warr[2], (char*)NULL);
            wait(&check);
        }
        else if (strcmp(Warr[0], "LoginLecturer") == 0)
        {


            pid = fork();
            if (pid == 0)
                execl("LoginLecturer", Warr[1], Warr[2], (char*)NULL);
            wait(&check);
        }
        else if (count == 1 && strcmp(Warr[0], "exit") == 0) {
            fprintf(stdout, "Goodbye...\n");
            exit(1);
        }
        else
        {
            fprintf(stdout, "Not supported\n");
        }
    }

    return 0;
}
void Makedirector()
{
    int i, j = 0, count = 0, userNumber = 0;
    char word[100], fileUser[100], filePass[100], id[100], name[100], directory[100] = "student/";
    int readfd;
    char buff[1024];
    ssize_t n;

    mkdir("Courses", 0777);
    int writefd, rbytes1, rbytes2;
    char whatInFile[1024], buff1[1024];
    char firstline[256] = "ID Name Day Start End\n";
    char secondline[256] = "61589 deep_learning Monday 17:00 20:00\n";
    writefd = open("Courses/Courses.txt", O_RDWR | O_CREAT, 0664);
    lseek(writefd, 0, SEEK_SET);
    if ((rbytes1 = read(writefd, whatInFile, 1024)) <= 0)
        write(writefd, firstline, strlen(firstline));
    if ((rbytes2 = read(writefd, buff1, 1024)) <= 0)
        write(writefd, secondline, strlen(secondline));

    mkdir("student", 0777);

    readfd = open("std_pass.txt", O_RDONLY);


    if (readfd == -1)
        Error("Error while reading std_Pass.txt");

    n = read(readfd, buff, 1024);
    buff[n] = '\0';
    if (n < 0)
    {
        Error("Error while reading from file descriptor");
    }

    for (i = 0; i < strlen(buff); i++)
    {


        if (buff[i] != ' ' && buff[i] != '\n')
        {
            word[j++] = buff[i];
        }
        else
        {
            word[j] = '\0';


            if (count != 0 && count != 1 && count != 2 && count != 4)
            {


                if (count % 4 == 0)
                {
                    strcpy(fileUser, word);
                }
                else if (count % 4 == 1)
                {
                    strcpy(filePass, word);
                }
                else if (count % 4 == 2)
                {
                    strcpy(id, word);
                    strcat(directory, word);
                    mkdir(directory, 0777);


                    tempfile(directory);
                    strcpy(directory, "student/");
                }
                else if (count % 4 == 3)
                {
                    strcpy(name, word);
                    userNumber++;
                }
            }
            count++;
            j = 0;
        }
    }

    close(readfd);
}
void tempfile(char* path)
{
    int fd;
    char myPath[100];
    char zero[2] = "0";

    strcpy(myPath, path);
    strcat(myPath, "/attempts.txt");
    fd = open(myPath, O_WRONLY | O_CREAT, 0777);

    if (fd == -1)
        Error("Something happend while creating attempts.txt");

    write(fd, &zero, 1);

    close(fd);
}
