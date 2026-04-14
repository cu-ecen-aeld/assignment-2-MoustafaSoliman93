#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <syslog.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>

int writer (const char *dir, const char *text, size_t size){
	openlog("Writer_log", 0, LOG_USER);
	int fd = open(dir , O_CREAT|O_RDWR,S_IRUSR|S_IWUSR|S_IRGRP|S_IWGRP|S_IROTH|S_IWOTH);
	if(fd == -1){
		//error
		syslog(LOG_ERR, "failed to open file: %s", strerror(errno));
		return -1;
	}
	else{
		ssize_t written_size = write(fd, text, size);
		if(written_size == -1){
			//error
			syslog(LOG_ERR, "failed to write: %s", strerror(errno));
			return -1;
		}
		else{
			syslog(LOG_DEBUG, "Writing %s to %s", text, dir);
		}
	}
	return 0;
}

int main(int argc, char *argv[]){
	if(argc < 3){
		printf("Missing arguments/n");
		return 1;
	}
	int result = writer(argv[1], argv[2], strlen(argv[2]));
	return result;
}
