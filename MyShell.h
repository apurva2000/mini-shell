#ifndef __MY_SHELL__
#define __MY_SHELL__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <fcntl.h>   // for open(), O_WRONLY, O_CREAT, O_TRUNC etc.
#include <signal.h>
#include <termios.h>
#include <errno.h>

/******************************************************************************/
/*                M A C R O  D E F I N I T I O N                              */
/******************************************************************************/

#define MAX_NO_OF_PATHS     70
#define MAX_ARGS            16
#define MAX_TOKENS          32
#define MAX_LEN             1024
#define MAX_NO_OF_COMMANDS  10

#define NONE                0
#define OVERWRITE           1
#define APPEND              2
#define INPUT               3

#define STRING_LEN  MAX_LEN

#define DIR_SEPARATOR   "/"
#define HOME_DELIMETER  "~"

#define EXIT_CMD 1
#define ECHO_CMD 2
#define TYPE_CMD 3
#define PWD_CMD  4
#define CD_CMD   5

#define FAILURE -1
#define SUCCESS 0

#define MAX_BG_JOBS 64

/******************************************************************************/
/*              S T R U C T U R E  D E F I N I T I O N                        */
/******************************************************************************/

typedef struct redirection_
{
  char cmd[MAX_LEN];
  char fileName[MAX_LEN];
  int mode;
} redirection_t;

/******************************************************************************/
/*              G L O B A L  V A R I A B L E S                                */
/******************************************************************************/
extern pid_t bg_pids[MAX_BG_JOBS];

extern int bg_count;

extern pid_t foreground_pid;

/******************************************************************************/
/*              F U N C T I O N  D E C L A R A T I O N                        */
/******************************************************************************/ 

void sigchld_handler(int sig);

void sigint_handler(int sig);

void sigstp_handler(int sig);

int getCommandType(char* command);

void workingOfExit(char* command);

void workingOfEcho(char* command);

void workingOfType(char* command);

int getFilePath(char* envVar, char* cmdToBeSearch, char* returnFilePath);

void executeCommand(char* command, int background);

void workingOfPwd();

void workingOfCD(char* command);

void stringToArr(char* command, char* delimeter, char retrnArr[][STRING_LEN], int *tokenCount);

void handleEscapeSeq(char* command);

void executePipeCommand(char* str, int background);

void trimspaces(char *str);

void parseRedirection(char *str, redirection_t *redir);

int applyRedirection(redirection_t *redir);

void tokenizecommand(char *cmd, char **args);

void executeRedirection(char *str, int mode, int background);

#endif