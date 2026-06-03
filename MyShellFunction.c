#include "MyShell.h"

pid_t bg_pids[MAX_BG_JOBS];
int bg_count = 0;
pid_t foreground_pid = 0;

void sigchld_handler(int sig)
{
    // signal handler — called automatically when any child exits
    (void)sig;
    pid_t pid;
    int i;   

    // WNOHANG — don't block, just check if any child exited
    // loop because multiple children may have exited at once
    while((pid = waitpid(-1, NULL, WNOHANG)) > 0)
    {
        for(i=0; i<bg_count; i++)
        {
            if(bg_pids[i] == pid)
            {
                bg_pids[i] = bg_pids[--bg_count];
                printf("\r$ ");
                fflush(stdout);
                break;
            }
        }
    }
}

void sigint_handler(int sig)
{
    (void)sig;

    if(foreground_pid > 0)
    {
        killpg(foreground_pid, SIGINT);
        printf("\n");  
        fflush(stdout);
    }
    else
    {
        printf("\n$ ");
        fflush(stdout);        
    }
}

void sigstp_handler(int sig)
{
    (void)sig;

    if(foreground_pid > 0)
    {
        killpg(foreground_pid, SIGTSTP);
    }
    else
    {
        printf("\n$ ");
        fflush(stdout);        
    }
}

int getCommandType(char* command)
{
    if(strcmp(command, "exit") == 0)
    {
        return EXIT_CMD;
    }
    if(strcmp(command, "echo") == 0)
    {
        return ECHO_CMD;
    }
    if(strcmp(command, "type") == 0)
    {
        return TYPE_CMD;
    }
    if(strcmp(command, "pwd") == 0)
    {
        return PWD_CMD;
    }
    if(strcmp(command, "cd") == 0)
    {
        return CD_CMD;
    }
    return FAILURE;
}

void workingOfExit(char* command)
{
    char copy[MAX_LEN];
    char *token;
    char *remstr;
    int code = 0;

    strncpy(copy, command, MAX_LEN);
    token = strtok_r(copy, " ", &remstr);
    token = strtok_r(NULL, " ", &remstr);

    if(token !=  NULL)
    {
        code = atoi(token);
    }

    exit(code);
}

void workingOfEcho(char* command)
{
    char *cmdstr;
    char *remstr;
    char cmdToprint[MAX_NO_OF_PATHS][STRING_LEN];
    int count = 0;
    int localcount = 0;

    cmdstr = strtok_r(command, " ", &remstr);
    if(cmdstr != NULL)
    {
        cmdstr = strtok_r(NULL, "", &remstr);

        if(cmdstr[0] == '"')
        {
            stringToArr(cmdstr, "\"", cmdToprint, &count);
            while(localcount != count)
            {
                if(cmdToprint[localcount][0] == ' ')
                {
                    localcount++;
                    continue;
                }
                printf("%s ", cmdToprint[localcount]);
                localcount++;
            }
        }
        else if(cmdstr[0] == '\'')
        {
            stringToArr(cmdstr, "'", cmdToprint, &count);
            while(localcount != count)
            {
                if(cmdToprint[localcount][0] == ' ')
                {
                    localcount++;
                    continue;
                }
                printf("%s ", cmdToprint[localcount]);
                localcount++;
            }
        }
        else
        {
            if(strchr(cmdstr, '\\') != NULL)
            {
                handleEscapeSeq(cmdstr);
            }
            else
            {
                printf("%s", cmdstr);
            }
        }
    }
    printf("\n");
}

void workingOfType(char* command)
{
    char *cmdstr;
    char *remstr;
    int returnType;
    char filepath[MAX_LEN];
    char commandCopy[MAX_LEN];
    int fileFoundFlag = 0;
    const char envVar[] = "PATH";
    int count = 0;

    strncpy(commandCopy, command, MAX_LEN);
    cmdstr = strtok_r(commandCopy, " ", &remstr);
    if(cmdstr == NULL)
    {
        printf("Empty command.\n");
        return;
    }
    while(cmdstr != NULL)
    {
        cmdstr = strtok_r(NULL, " ", &remstr);
        if(cmdstr == NULL)
        {
            if(count == 0)
            {
                printf("Enter command after type.\n");
            }
            return;
        }
        returnType = getCommandType(cmdstr);

        if(returnType == FAILURE)
        {
           fileFoundFlag = getFilePath((char *)envVar, cmdstr, filepath);
           
           if(fileFoundFlag == 0)
           {
              printf("%s is in %s\n", cmdstr, filepath);
           }
           else
           {
              printf("%s: not found\n", cmdstr);
           }
        }
        else
        {
           printf("%s is a shell builtin\n", cmdstr);
        }
        count++;
    }
}

int getFilePath(char* envVar, char* cmdToBeSearch, char* returnFilePath)
{
    char pathArr[MAX_NO_OF_PATHS][STRING_LEN];
    char filepath[MAX_LEN * 2];
    char tempPath[MAX_LEN];
    int pathCount = 0;
    int icounter = 0;
    int fileFoundFlag = 0;

    strncpy(tempPath, getenv(envVar), MAX_LEN);

    stringToArr(tempPath, ":", pathArr, &pathCount);
    for(icounter=0; icounter<pathCount; icounter++)
    {
        snprintf(filepath,
                 sizeof(filepath),
                 "%s%s%s",
                 pathArr[icounter],
                 DIR_SEPARATOR,
                 cmdToBeSearch);

        if(access(filepath, F_OK) == 0)
        {
            fileFoundFlag = 1;
            break;
        }
    }
    if(fileFoundFlag == 1)
    {
        strncpy(returnFilePath, filepath, MAX_LEN);
        return SUCCESS;
    }

    return FAILURE;
}

void workingOfPwd()
{
    char pwd[MAX_LEN];

    if(getcwd(pwd, MAX_LEN) != NULL)
    {
        printf("%s\n", pwd);
        return;
    }

    printf("Unable to get present working directory.");
}

void workingOfCD(char* command)
{
    char commandCopy[MAX_LEN];
    char temparr[MAX_NO_OF_PATHS][STRING_LEN];
    int count;

    strncpy(commandCopy, command, MAX_LEN);

    stringToArr(commandCopy, " ", temparr, &count);

    if(strcmp(temparr[1], HOME_DELIMETER) == 0)
    {
        strncpy(temparr[1], getenv("HOME"), STRING_LEN);
    }

    if(chdir(temparr[1]) == FAILURE)
    {
        printf("%s: %s: No such file or directory\n", temparr[0], temparr[1]);
    }

}

void stringToArr(char* command, char* delimeter, char retrnArr[][STRING_LEN], int *tokenCount)
{
    char *cmdstr;
    char *saveptr;
    int count=0;

    cmdstr = strtok_r(command, delimeter, &saveptr);
    while(cmdstr != NULL && count < MAX_NO_OF_PATHS)
    {
        strncpy(retrnArr[count], cmdstr, STRING_LEN);
        count++;
        cmdstr = strtok_r(NULL, delimeter, &saveptr);
    }

    *tokenCount = count;
}

void handleEscapeSeq(char* command)
{
    char origString[STRING_LEN];
    char escapeSeqArray[MAX_NO_OF_PATHS][STRING_LEN];
    int count = 0;

    strncpy(origString, command, STRING_LEN);

    stringToArr(origString, "\\", escapeSeqArray, &count);

    for(int i=0; i<count; i++)
    {
        if(escapeSeqArray[i][0] == ' ')
        {
            printf("%s%s", " ", escapeSeqArray[i] + 1);
        }
        else if(escapeSeqArray[i][0] == '\\')
        {
            printf("%s%s", "\\", escapeSeqArray[i] + 1);
        }
        else if(escapeSeqArray[i][0] == 'n')
        {
            printf("\n%s", escapeSeqArray[i] + 1);
        }
        else if(escapeSeqArray[i][0] == ' ')
        {
            printf("%s%s", " ", escapeSeqArray[i] + 1);
        }
        else if(escapeSeqArray[i][0] == '$')
        {
            printf("%s%s", " ", escapeSeqArray[i] + 1);
        }
        else
        {
            printf("%s", escapeSeqArray[i]);
        }
    }

}

void trimspaces(char *str)
{
    int start = 0;
    int end = strlen(str) - 1;
    int i=0;

    while(str[start] == ' ')
    {
        start++;
    }
    while(end > start && str[end] == ' ')
    {
        end--;
    }

    for(i=0; i<=end-start; i++)
    {
        str[i] = str[start+i];
    }
    str[i] = '\0';
}

void parseRedirection(char *str, redirection_t *redir)
{
    char *pos;

    if(strstr(str, ">>") != NULL)
    {
        redir->mode = APPEND;
        pos = strstr(str, ">>");
        strncpy(redir->cmd, str, pos - str);
        redir->cmd[pos - str] = '\0';
        strncpy(redir->fileName, pos + 2, MAX_LEN);
    }
    else if(strchr(str, '>') != NULL)
    {
        redir->mode = OVERWRITE;
        pos = strchr(str, '>');
        strncpy(redir->cmd, str, pos - str);
        redir->cmd[pos - str] = '\0';
        strncpy(redir->fileName, pos + 1, MAX_LEN);
    }
    else if(strchr(str, '<') != NULL)
    {
        redir->mode = INPUT;
        pos = strchr(str, '<');
        strncpy(redir->cmd, str, pos - str);
        redir->cmd[pos - str] = '\0';
        strncpy(redir->fileName, pos + 1, MAX_LEN);
    }
    else
    {
        redir->mode = NONE;
        strncpy(redir->cmd, str, MAX_LEN);
        redir->fileName[0] = '\0';
    }

    trimspaces(redir->cmd);
    trimspaces(redir->fileName);
}

int applyRedirection(redirection_t *redir)
{
    int fd;

    if(redir->mode == NONE)
    {
        return SUCCESS;
    }
    else if (redir->mode == OVERWRITE)
    {
        // O_WRONLY - Write only
        // O_CREAT  - create if doesn't exist
        // O_TRUNC  - truncate (clear) if present
        // 0644     - file permission (rw-r--r--)
        fd = open(redir->fileName, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    }
    else if (redir->mode == APPEND)
    {
        fd = open(redir->fileName, O_WRONLY | O_CREAT | O_APPEND, 0644);
    }
    else
    {
        fd = open(redir->fileName, O_RDONLY);
    }

    if (fd == -1)
    {
        perror("open failed");
        return FAILURE;
    }

    if (redir->mode == OVERWRITE || redir->mode == APPEND)
    {
        dup2(fd, STDOUT_FILENO);
    }
    else
    {
        dup2(fd, STDIN_FILENO);
    }

    close(fd);
    return SUCCESS;
}

void tokenizecommand(char *cmd, char **args)
{
    char *token;
    char *saveptr;
    int i = 0;

    token = strtok_r(cmd, " ", &saveptr);
    while(token != NULL && i < MAX_LEN - 1)
    {
        args[i++] = token;
        token = strtok_r(NULL, " ", &saveptr);
    }
    args[i] = NULL;
}

void executeCommand(char* command, int background)
{
    char *cmdstr;
    char *remstr;
    char filepath[MAX_LEN];
    char commandCopy[MAX_LEN];
    char *args[MAX_NO_OF_PATHS];
    int icounter = 0;
    pid_t pid;
    int status;

    strncpy(commandCopy, command, MAX_LEN);

    cmdstr = strtok_r(commandCopy, " ", &remstr);
    while(cmdstr != NULL && icounter < MAX_NO_OF_PATHS - 1)
    {
        args[icounter++] = cmdstr;
        cmdstr = strtok_r(NULL, " ", &remstr);
    }
    args[icounter] = NULL;

    if(getFilePath("PATH", args[0], filepath) == FAILURE)
    {
        printf("%s: command not found.\n", args[0]);
        return;
    }

    pid = fork();

    if(pid < 0)
    {
        perror("fork failed");
        return;
    }

    setpgid(pid, pid);

    if(pid == 0)
    {
        setpgid(0, 0);

        //signal(SIGINT, SIG_DFL);
        //signal(SIGTSTP, SIG_DFL);

        execvp(args[0], args);

        perror("execvp failed");
        exit(1);
    }

    if (background == 1)
    {
        bg_pids[bg_count++] = pid;
        printf("[background] PID %d started.\n", pid);
    }
    else
    {
        foreground_pid = pid;
        waitpid(pid, &status, WUNTRACED);
        if(WIFSTOPPED(status))
        {
            printf("\n[stopped] PID %d\n", pid);
        }
        foreground_pid = 0;         
    }
}

void executePipeCommand(char* str, int background)
{
    char copy[MAX_LEN];
    char cmds[MAX_ARGS][MAX_LEN];
    char *args[MAX_ARGS];
    char *token;
    char *saveptr = NULL;
    pid_t pids[MAX_ARGS];
    int pipes[MAX_ARGS][2];
    int cmdCount = 0;
    int i, j, k;
    redirection_t redir;
    int retVal = SUCCESS;
    int status;

    strncpy(copy, str, MAX_LEN);

    token = strtok_r(copy, "|", &saveptr);
    while(token != NULL && cmdCount < MAX_ARGS)
    {
        strncpy(cmds[cmdCount], token, MAX_LEN);
        trimspaces(cmds[cmdCount]);
        cmdCount++;
        token = strtok_r(NULL, "|", &saveptr);
    }

    for(i=0; i<cmdCount-1; i++)
    {
        if(pipe(pipes[i]) == -1)
        {
            perror("pipe failed");
            return;
        }
    }

    for(i=0; i<cmdCount; i++)
    {
        pids[i] = fork();

        if(pids[i] < 0)
        {
            perror("fork failed");
            return;
        }

        setpgid(pids[i], pids[i]);

        if(pids[i] == 0)
        {
            setpgid(0, 0);
            //signal(SIGINT, SIG_DFL);
            //signal(SIGTSTP, SIG_DFL);

            if(i > 0)
            {
                dup2(pipes[i-1][0], STDIN_FILENO);
            }
            if(i < cmdCount - 1)
            {
                dup2(pipes[i][1], STDOUT_FILENO);
            }

            for(j=0; j<cmdCount-1; j++)
            {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }

            parseRedirection(cmds[i], &redir);
            retVal = applyRedirection(&redir);
            if(retVal == FAILURE)
            {
                return;
            }

            tokenizecommand(redir.cmd, args);

            execvp(args[0], args);
            perror("execvp failed");
            exit(1);
        }
    }

    for(i=0; i<cmdCount-1; i++)
    {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }

    if(background == 1)
    {
        bg_pids[bg_count++] = pids[0];
        printf("[background] PID %d started.\n", pids[0]);
    }
    else
    {
        foreground_pid = pids[0]; 
        for(i=0; i<cmdCount; i++)
        {
            waitpid(pids[i], &status, WUNTRACED);
        }
        if(WIFSTOPPED(status))
        {
            printf("\n[stopped] PID %d\n", pids[0]);
        }
        foreground_pid = 0; 
    }
}

void executeRedirection(char *str, int mode, int background)
{
    redirection_t redir;
    char *args[MAX_ARGS];
    pid_t pid;
    int k = 0;
    int retVal = SUCCESS;
    int status;

    parseRedirection(str, &redir);

    pid = fork();

    if(pid < 0)
    {
        perror("fork failed");
        return;
    }

    setpgid(pid, pid); 

    if(pid == 0)
    {
        setpgid(0, 0);
        //signal(SIGINT, SIG_DFL);
        //signal(SIGTSTP, SIG_DFL);

        retVal = applyRedirection(&redir);
        if(retVal == FAILURE)
        {
            return;
        }

        tokenizecommand(redir.cmd, args);

        execvp(args[0], args); 
        perror("execvp failure");
        exit(1);
    }

    if(background == 1)
    {
        bg_pids[bg_count++] = pid;
        printf("[background] PID %d started.\n", pid);
    }
    else
    {
        foreground_pid = pid; 
        waitpid(pid, &status, WUNTRACED);
        if(WIFSTOPPED(status))
        {
            printf("\n[stopped] PID %d\n", pid);
        }
        foreground_pid = 0; 
    }     
}