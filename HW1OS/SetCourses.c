#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>

void writeToCourses(char* courseCode, char* courseName, char* courseDay, char* startTime, char* endTime);
int main(int argc, char* argv[])
{
    char* courseCode, * courseName, * courseDay, * startTime, * endTime;

    courseCode = argv[0];
    courseName = argv[1];
    courseDay = argv[2];
    startTime = argv[3];
    endTime = argv[4];

    writeToCourses(courseCode, courseName, courseDay, startTime, endTime);
}
void writeToCourses(char* courseCode, char* courseName, char* courseDay, char* startTime, char* endTime)
{
    int writefd;
    char whatInFile[1024];
    ssize_t n;
    char courseInfo[256];
    int rbytes;
    char firstline[256] = "ID Name Day Start End\n ";
    writefd = open("Courses/Courses.txt", O_RDWR | O_CREAT, 0664);
    lseek(writefd, 0, SEEK_SET);
    if ((rbytes = read(writefd, whatInFile, 1024)) <= 0)
        write(writefd, firstline, strlen(firstline));
    lseek(writefd, 0, SEEK_END);
    if (strlen(whatInFile) != 0)
    {

        strcpy(courseInfo, "");
        strcat(courseInfo, courseCode);
        strcat(courseInfo, " ");
        strcat(courseInfo, courseName);
        strcat(courseInfo, " ");
        strcat(courseInfo, courseDay);
        strcat(courseInfo, " ");
        strcat(courseInfo, startTime);
        strcat(courseInfo, " ");
        strcat(courseInfo, endTime);

        write(writefd, &courseInfo, strlen(courseInfo));
    }
    write(writefd, "\n", 1);
    close(writefd);
    printf("Successfully created Course\n");

    exit(1);
}