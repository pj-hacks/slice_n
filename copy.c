#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <unistd.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include "../lib/error_functions.h"

#ifndef BUF_SIZE
#define BUF_SIZE 1024
#endif

char buffer[BUF_SIZE];
int pos;


int main(int argc, char *argv[])
{
  int inputFd, outputFd, openFlags;
  mode_t filePerms;
  ssize_t numRead, max_read;

  if(argc <= 2 || argc > 4 || (strcmp(argv[1], "--help") == 0))
  {
    // usageErr("%s source_name destination", argv[0]);
    printf("Error        :     command not complete, expected arguments, \n");
    printf("Template     :     ./copy <source_name> <destination> o<offset> b<numByte>\n");
    printf("\n");
    printf("source_name  :     Name of the file of which you want to copy from.\n");
    printf("destination  :     Name of the file you want to copy to.\n");

    printf("\n                        optional                          \n\n");

    printf("offset       :     The starting point of the operation.            input it with the letter 'o<number>' \n");
    printf("numByte      :     Numbers of bytes to be copied to the file.      input it with the letter 'b<number>' \n");
    printf("you can only use one at a time......\n");
    return 1;
  }

  /* Open input and output files */

  // printf("me");
  printf("\nargc = %s\n", argv[argc]);
  // printf("character = %c \n", argv[3][0]);
  // max_read = atoi(&argv[3][1]);
  // printf("\nmax_read = %lu\n", max_read);

  /* source file */
  inputFd = open(argv[1], O_RDONLY);
  if(inputFd == -1)
  {
    perror("readonly");
    return 1;
  }

  // setting flags and permissions
  openFlags = O_CREAT | O_WRONLY | O_TRUNC;
  filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP | S_IROTH | S_IWOTH; /*rw-rw-rw */
  outputFd = open(argv[2], openFlags, filePerms);
  if (outputFd == -1)
  {
    perror("outputFd");
    return 1;
  }

  // will run if only two argument are entered
  if (argc == 3)
  {
    while((numRead = read(inputFd, buffer, BUF_SIZE)) > 0)
    {
        if(write(outputFd, buffer, numRead) != numRead)
          fatal("couldn't write whole buffer");
    }
    if (numRead == -1)
    {
      perror("read");
      exit(EXIT_FAILURE);
    }
    return 1;
  }

  // used to see which option was selected
  // will stop and excecute only one command
  for(pos = 3; pos < argc; pos++)
  {
    switch(argv[pos][0])
    {
      case 'o':
      case 'O':
        // 'o' represent offset, so we look for the offset and then read from there
        printf("ofset\n");
        if(lseek(inputFd, atoi(&argv[pos][1]), SEEK_SET) != -1)
          while((numRead = read(inputFd, buffer, BUF_SIZE)) > 0)
          {
            if(numRead == -1)
            {
              perror("read");
              exit(EXIT_FAILURE);
            }

            else{
              if(write(outputFd, buffer, numRead) != numRead)
              fatal("couldn't write whole buffer");
            }
          }
        break;

      case 'b':
      case 'B':
        // 'b' represent the number of bytes to be read to the targer
        max_read = atoi(&argv[pos][1]);
        if ( (numRead = read(inputFd, buffer, max_read) ) == -1){
          perror("read");
          return 1;
        }
        if(write(outputFd, buffer, numRead) != numRead){
          perror("write");
          return 1;
        }
        break;
    }
    printf("\n%d\n", pos);
  }

  // closing the file
  close(inputFd);
  close(outputFd);

  exit(EXIT_SUCCESS);
}
