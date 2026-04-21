#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
char* showCourses();
void getNewCourse();
void Error(char* msg);
void Error(char* msg) {
    perror(msg);
    exit(1);
}
int main(int argc, char* argv[]) {
    getNewCourse();
    exit(1);
}

char* showCourses()
{
    int rbytes;
    char* buff = malloc(sizeof(char) * 1024);
    ssize_t k;

    rbytes = open("Courses/Courses.txt", O_RDONLY);


    if (rbytes == -1)
        Error("Error while reading Courses.txt");

    k = read(rbytes, buff, 1024);
    buff[k] = '\0';
    if (k < 0)
    {
        Error("Error while reading from file descriptor");
    }
    else
    {
        buff[k] = '\0';
        return buff;
    }
}
void getNewCourse()
{
    int i, j = 0, count = 0;
    char* file;
    char newCourse[1][256], temp[256];

    file = showCourses();
    for (i = 0; i < strlen(file); i++)
    {

        if (file[i] != '\n')
        {
            temp[j++] = file[i];
        }
        else
        {
            temp[j] = '\0';
            strcpy(newCourse[0], temp);
            j = 0;
        }
    }

    printf("%s\n", newCourse[0]);
}
