#include <stdio.h>
#include <unistd.h>
#include <fcntl.h>
#include <ctype.h>
#include <string.h>
#include <sys/wait.h>


int main (){
int fds[2];
pipe(fds);

int pid =  fork();
int n;

if(pid == 0){
close (fds[1]);
char letts[100];

while ((n = read(fds[0], letts, sizeof(letts))) > 0){
for(int i = 0; i < n; i++){
letts[i] = toupper((unsigned char) letts[i]);}
printf("new letters: %s\n", letts);
}
close (fds[0]);

}

else if (pid < 0) {
perror("fork failed.");
return 0;

}

else {
close (fds[0]);
char letts[] = "tgit. thank God is Thursday";
write(fds[1], letts, sizeof(letts));
close(fds[1]);
wait(NULL);
}

return 0;
}


