#include <fcntl.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

int fd;
char *line;
size_t line_len;
int n;
int counter = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void * writer (void *arg) {
  for (int i = 0; i < n; i++) {
pthread_mutex_lock(&lock);
write(fd, line, line_len);
write (fd, "\n", 1);
counter++;
pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
if (argc != 3) {
printf("Usage: %s <help> <3>\n", argv[0]);
        return 1;

 }
    sscanf(argv[2], "%d", &n);
line_len = strlen(argv[1]) + 1;
line = malloc(line_len + 1);
strcpy(line, argv[1]);
   fd = open("output.txt", O_WRONLY | O_CREAT | O_TRUNC, 0644);
   if (fd < 0) { perror("open"); return 1; }
pthread_t t1, t2;
pthread_create(&t1, NULL, writer, NULL);
pthread_create(&t2, NULL, writer, NULL);
pthread_join(t1, NULL);
pthread_join(t2, NULL);

printf("Total lines written: %d\n", counter);

close(fd);
    return 0;
}
