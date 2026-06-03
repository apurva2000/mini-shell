#include "MyShell.h"

int background = 0;

int main()
{
    char str[MAX_LEN];
    char origStr[MAX_LEN];
    char *command;
    char *saveptr;
    int cmdtype = 0;
    char delimeter = '|';
    char *result;
    struct sigaction sa;
    struct sigaction sa_int;
    struct sigaction sa_stp;

    sa.sa_handler = sigchld_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = SA_RESTART;
    sigaction(SIGCHLD, &sa, NULL);

    sa_int.sa_handler = sigint_handler;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa_int, NULL);

    sa_stp.sa_handler = sigstp_handler;
    sigemptyset(&sa_stp.sa_mask);
    sa_stp.sa_flags = SA_RESTART;
    sigaction(SIGTSTP, &sa_stp, NULL);

    while(1)
    {
        background = 0;

        printf("$ ");
        fgets(str, MAX_LEN, stdin);
        str[strcspn(str, "\n")] = 0;

        if(strlen(str) == 0)
        {
            continue;
        }

        if(strlen(str) < MAX_LEN)
        {
            strcpy(origStr, str);
        }
        else
        {
            printf("Input Command size is greater than or equal to %d", MAX_LEN);
            return 0;
        }

        trimspaces(origStr);
        if(origStr[strlen(origStr) - 1] == '&')
        {
            background = 1;
            origStr[strlen(origStr) - 1] = '\0';
            trimspaces(origStr);
            strncpy(str, origStr, MAX_LEN);
        }

        if(strchr(origStr, '|') != NULL)
        {
            executePipeCommand(origStr, background);
        }
        else if(strstr(origStr, ">>") != NULL)
        {
            executeRedirection(origStr, APPEND, background);
        }
        else if(strchr(origStr, '>') != NULL)
        {
            executeRedirection(origStr, OVERWRITE, background);
        }
        else if(strchr(origStr, '<') != NULL)
        {
            executeRedirection(origStr, INPUT, background);
        }
        else
        {
            command = strtok_r(str, " ", &saveptr);
            cmdtype = getCommandType(command);

            switch(cmdtype)
            {
                case EXIT_CMD:
                   workingOfExit(origStr);
                   break;

                case ECHO_CMD:
                   workingOfEcho(origStr);
                   break;

                case TYPE_CMD:
                   workingOfType(origStr);
                   break;

                case PWD_CMD:
                   workingOfPwd();
                   break;

                case CD_CMD:
                   workingOfCD(origStr);
                   break;

                default:
                   executeCommand(origStr, background);
            }
        }
    }
    return 0;
}
