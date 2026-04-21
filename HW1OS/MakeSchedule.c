#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
void checkEmpty(char* sid);
void checkIfscheduleExsits(char* Sid);
void Error(char* msg);
char* showCourses();
char* getcourse(int index);
int checkIfCourseExist(char* courseId);
void MakeSchedule(char* courseinfo, char* sid);
void Error(char* msg) {
	perror(msg);
	exit(1);
}
void checkIfscheduleExsits(char* Sid) {
	int file, rbytes;
	char buff[1024];
	char path[256] = "student/";
	char firsrln[256] = "ID Name Day Start End\n";
	strcat(path, Sid);
	strcat(path, "/Schedule.txt");
	file = open(path, O_WRONLY | O_CREAT, 0664);
	if (file == -1) {
		Error("Error create Schedule.txt file");
	}
	lseek(file, 0, SEEK_SET);
	if (rbytes = read(file, buff, 1024) <= 0) {
		write(file, firsrln, strlen(firsrln));
	}
	close(file);
}
int checkIfCourseExist(char* courseId)
{
	int i, j = 0, count = 0;
	char* coursesInFile;
	char lastCourse[1][256], word[256];
	int index = 0;

	coursesInFile = showCourses();
	for (i = 0; i < strlen(coursesInFile); i++)
	{

		if (coursesInFile[i] != ' ' && coursesInFile[i] != '\0' && coursesInFile[i] != '\n')
		{
			word[j++] = coursesInFile[i];
		}
		else
		{
			word[j] = '\0';
			if (count % 5 == 0)
			{
				if (strcmp(courseId, word) == 0)
					return count;
			}
			count++;
			strcpy(lastCourse[0], word);
			j = 0;
		}
	}

	free(coursesInFile);
	return 0;
}
char* showCourses() {
	int file;
	char* buff = malloc(sizeof(char) * 1024);
	ssize_t k;

	file = open("Courses/Courses.txt", O_RDONLY);
	if (file == -1) {
		fprintf(stdout, "Error reading From Courses file");
	}
	k = read(file, buff, 1024);
	buff[k] = '\n';
	if (k < 0) {
		fprintf(stdout, "Error to read from file ");
	}
	else {
		buff[k] = '\0';
		return buff;
	}
}
char* getcourse(int index) {
	int i, j = 0, count = 0;
	char* Coursesfile;
	char* word = malloc(sizeof(char) * 256);
	Coursesfile = showCourses();
	for (i = 0; i < strlen(Coursesfile); i++) {
		if (Coursesfile[i] != '\n') {
			word[j] = Coursesfile[i];
			j++;
		}
		else {
			word[j] = '\0';
			if (count == index / 5) {
				fprintf(stdout, "%s", word);
				return word;
			}
			count++;
			j = 0;
		}
	}
	free(Coursesfile);
	return NULL;

}
void MakeSchedule(char* courseinfo, char* sid) {
	int info;
	char buff[1024];
	char path[256] = "/student";
	strcat(path, sid);
	strcat(path, "/Schedule.txt");
	strcpy(buff, courseinfo);
	info = open(path, O_RDWR | O_APPEND);
	if (info == -1) {
		Error("Error reading from Schedule");
	}
	fprintf(stdout, "%s", courseinfo);
	write(info, &buff, strlen(courseinfo));
	close(info);
}
void checkEmpty(char* sid) {
	int file;
	char buff[1024];
	ssize_t k;
	char firsrln[256] = "ID Name Day Start End";
	char path[256] = "student/";
	strcat(path, sid);
	strcat(path, "/ Schedule.txt");
	file = open(path, O_RDONLY);
	if (file == -1) {
		fprintf(stdout, "Error reading from Schrdule.txt");
	}
	read(file, buff, 256);
	if (strlen(buff) <= strlen(firsrln)) {
		remove(path);
	}
}
int main(int argc, char* argv[])
{
	char userCourse[256], userChoice[256];
	char* courseInformation;
	int courseCheckStatus = 0;
	checkIfscheduleExsits(argv[0]);

	while (strcmp(userCourse, "Exit") != 0 && strcmp(userChoice, "Exit") != 0)
	{


		fgets(userCourse, 256, stdin);
		userCourse[strlen(userCourse) - 1] = '\0';


		if (strcmp(userCourse, "Exit") == 0)
		{
			checkEmpty(argv[0]);
		}
		courseCheckStatus = checkIfCourseExist(userCourse);
		if (courseCheckStatus == 0)
		{
			printf("Course does not Exist!\n");
		}
		else
		{
			courseInformation = getcourse(courseCheckStatus);

			fgets(userChoice, 256, stdin);
			userChoice[strlen(userChoice) - 1] = '\0';
			if (strcmp(userChoice, "Confirm") == 0)
			{

				strcat(courseInformation, "\n");
				MakeSchedule(courseInformation, argv[0]);
				printf("Wrote course to Schedule.txt of userid: %s\n", argv[0]);
			}
			else
			{
				printf("Didn't wrote to schedule because not confirmed\n");
				if (strcmp(userChoice, "Exit") == 0)
					checkEmpty(argv[0]);
			}
		}
	}
}