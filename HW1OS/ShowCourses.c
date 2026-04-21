#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
void showCourses();
int main(int argc, char* argv[]) {
	showCourses();
	exit(1);
}
void showCourses() {
	int file;
	char buff[1024];
	ssize_t k;

	file = open("Courses/Courses.txt", O_RDONLY);
	if (file == -1) {
		fprintf(stdout, "Error reading From Courses file\n");
		exit(1);
	}
	k = read(file, buff, 1024);
	buff[k] = '\n';
	if (k < 0) {
		fprintf(stdout, "Error to read from file\n");
	}
	else {
		buff[k] = '\0';
		fprintf(stdout, "%s", buff);
	}
}