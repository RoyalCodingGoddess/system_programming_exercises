#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

int counter = 0;
char recieved_username[100];
int recieved_counter;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void * countfunc (void *arg){
  for (int i = 0; i < 3; i++){
pthread_mutex_lock(&lock);
counter++;
pthread_mutex_unlock(&lock);
}
  return NULL;
}

int main(){
char username[100];
char * user  = getenv("USER");
if (user != NULL)
strcpy(username, user);
else strcpy(username, "unknown user");

pthread_t t1, t2;  

pthread_create(&t1, NULL, countfunc, NULL);
pthread_create(&t2, NULL, countfunc, NULL);
pthread_join(t1, NULL);
pthread_join(t2, NULL);

pthread_mutex_destroy(&lock);
int fds[2];
pipe(fds);
pid_t pid = fork();

if (pid > 0) {
close (fds[0]);
write (fds[1], username, sizeof(username));
write(fds[1], &counter, sizeof(counter));
close(fds[1]);
wait(NULL);
}

else if (pid == 0){
close(fds[1]);
read(fds[0], recieved_username, sizeof(recieved_username));
read(fds[0], &recieved_counter, sizeof(recieved_counter));

close(fds[0]);
}

FILE * file = fopen("status.txt", "w");
if (file == NULL){
perror("file error");
exit(1);
}

fprintf (file, "username: %s | final count: %d\n", username, counter);
fclose(file);

return 0;
}
