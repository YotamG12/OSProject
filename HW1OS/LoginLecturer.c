#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int openfilelog(char* Username, char* Passward);
int LoginAttempts(char* Wordb, char* Username, char* Passward);
void Error(char* msg);
void Error(char* msg) {
	perror(msg);
	exit(1);
}
int main(int argc, char* argv[]) {
	if (argc != 2) {
		Error("mising username or passward, Enter again please\n");
	}
	if (openfilelog(argv[0], argv[1]) == 0) {
		execl("Lec_shell", NULL);
	}
	else
	{
		exit(1);
	}

}
int openfilelog(char* Username, char* Passward) {

	int file;
	char buff[1024];
	ssize_t k;
	file = open("lec_pass.txt", O_RDONLY);
	if (file == -1) {
		Error("error reding from lec_pass.txt");
	}
	k = read(file, buff, 1024);
	buff[k];
	if (k < 0) {
		Error("error on reading from the file.");
	}
	else {
		buff[k] = '\0';
		close(file);
		return LoginAttempts(buff, Username, Passward);
	}

}
int LoginAttempts(char* Wordb, char* Username, char* Passward) {
	int i, j = 0, count = 0, Usernum = 0;
	char word[256], Userfile[256], filePass[256];
	for (i = 0; i < strlen(Wordb); i++) {
		if (Wordb[i] != ' ' && Wordb[i] != '\n') {
			word[j++] = Wordb[i];
		}
		else
		{
			word[j] = '\0';
			if (count != 0 && count != 1) {
				if (count % 4 == 0) {
					strcpy(Userfile, word);
				}
				if (count % 4 == 1) {
					strcpy(filePass, word);
					if (strcmp(Userfile, Username) == 0) {
						if (strcmp(filePass, Passward) == 0) {

							return 0;

						}
						else {
							fprintf(stdout, "Incorrect Passward\n");

						}
					}
				}
			}
			count++;
			j = 0;
		}
	}
	fprintf(stdout, "Student not found\n");
	return 1;
}