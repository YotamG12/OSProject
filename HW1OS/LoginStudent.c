#include <stdio.h>
#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int openfilelog(char* Username, char* Passward);
int LoginAttempts(char* Wordb, char* Username, char* Passward);
int Atteptscounter(char* id, int addAttempts);
char UsernameG[200], UserIdG[200];
void Error(char* msg) {
	perror(msg);
	exit(1);
}
int main(int argc, char* argv[]) {
	int check;
	if (argc != 2) {
		Error("mising username or passward, Enter again please\n");
	}
	check = openfilelog(argv[0], argv[1]);
	if (check == 0) {
		execl("Std_shell", "0", UsernameG, UserIdG, NULL);
	}
	else if (check == 2)
	{
		execl("Std_shell", "2", UsernameG, UserIdG, NULL);
	}
	else {
		exit(1);
	}

}
int  openfilelog(char* Username, char* Passward) {
	int file;
	char buff[1024];
	size_t k;
	file = open("std_pass.txt", O_RDONLY);
	if (file == -1) {
		Error("error reding from std_pass.txt");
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
	char word[256], Userfile[256], filePass[256], UserID[256];
	for (i = 0; i < strlen(Wordb); i++) {
		if (Wordb[i] != ' ' && Wordb[i] != '\n') {
			word[j++] = Wordb[i];
		}
		else
		{
			word[j] = '\0';
			if (count != 0 && count != 1 && count != 2) {
				if (count % 4 == 0) {
					strcpy(Userfile, word);
				}
				if (count % 4 == 1) {
					strcpy(filePass, word);
				}
				if (count % 4 == 2) {
					if (strcmp(Userfile, Username) == 0) {
						strcpy(UserID, word);
						strcpy(UsernameG, Userfile);
						strcpy(UserIdG, UserID);
						if (strcmp(filePass, Passward) == 0) {
							if (Atteptscounter(UserID, 0) < 3) {

								return 0;
							}
							if (Atteptscounter(UserID, 0 > 2)) {
								fprintf(stdout, "Account Locked");
								return 2;
							}

						}
						else {
							fprintf(stdout, "Incorrect Passward\n");
							int x = Atteptscounter(UserID, 1);

							if (x > 2) {
								fprintf(stdout, " %s account Blocked!\n", Username);
							}
							return 1;
						}
					}
				}
			}
			count++;
			j = 0;
		}
	}
	fprintf(stdout, "Student not found !\n");
	return 1;
}
int Atteptscounter(char* id, int addAttempts) {
	int file1, Attemptcounter;
	char Path[256] = "student/";
	char buff[256];
	strcat(Path, id);
	strcat(Path, "/attempts.txt");
	file1 = open(Path, O_RDONLY, 0777);
	if (file1 == -1) {
		Error("Error reading from attempts.txt");
	}
	read(file1, buff, 256);
	Attemptcounter = atoi(buff);
	Attemptcounter += addAttempts;


	close(file1);
	file1 = open(Path, O_WRONLY, 0777);
	if (file1 == -1) {
		Error("Error reading from attempts.txt");
	}

	sprintf(buff, "%d", Attemptcounter);
	write(file1, &buff, strlen(buff));
	close(file1);
	return Attemptcounter;

}