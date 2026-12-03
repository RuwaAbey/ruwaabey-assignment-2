#include <syslog.h>
#include <fcntl.h> // open()
#include <unistd.h>
#include <string.h>

int main(int argc, char	*argv[]){

	openlog("writer", 0, LOG_USER);

	if (argc < 3){
		syslog(LOG_ERR, "Invalid Number of arguments: %d", argc);
		closelog();
		return 1;
	}

        const char *writefile = argv[1];
	const char *writestr = argv[2];

	int fd = open(writefile, O_RDWR | O_CREAT, S_IRWXU | S_IRWXG | S_IRWXO);

	if ( fd == -1 ) {
		syslog(LOG_ERR, "Error opening %s", writefile);
		closelog();
		return 1;
	} 

	syslog(LOG_DEBUG, "Writing %s to %s", writestr, writefile);

	ssize_t bytes = write(fd, writestr, strlen(writestr));

	if ( bytes != (ssize_t)(strlen(writestr)) ) {
		syslog(LOG_ERR, "Could not write complete string to %s", writefile);
		closelog();
		return 1;
	}

	if ( close(fd) == -1 ) {
		syslog(LOG_ERR, "Could not close file %s", writefile);
		closelog();
		return 1;
	}

	closelog();

	return 0;

}
