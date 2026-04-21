#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void showSchedule(char* Uid);
void Error(char* msg);
void Error(char* msg) {
	perror(msg);
	exit(1);
}
int main(int argc, char* argv[]) {
	showSchedule(argv[0]);
	exit(1);
}
void showSchedule(char* Uid) {
	int file;
	char buff[1024];
	ssize_t k;
	char path[256] = "student/";
	strcat(path, Uid);
	file = open(path, O_RDONLY);
	if (file == -1) {
		Error("Student not found");
	}
	close(file);
	strcat(path, "/Schedule.txt");
	file = open(path, O_RDONLY);
	if (file == -1) {
		Error("Student not sign up");
	}
	k = read(file, buff, 1024);
	buff[k] = '\0';
	if (k < 0) {
		Error("Student not sign up\n");
	}
	else {
		close(file);
		fprintf(stdout, "%s\n", buff);
	}
}