/*
Name : D.Vamsi
Description : Minishell project.
Date : 03/02/26
*/

#include "header.h"

char *ext_cmd[152];
int pid = 0;
extern char prompt[25];
extern int status;
char *command;
Slist *head = NULL;

void scan_input(char *prompt, char *input_string)
{
    extract_external_commands(ext_cmd);
    signal(SIGINT, signal_handler);
    signal(SIGTSTP, signal_handler);
    while(1)
    {
        char str[20];
        printf(ANSI_COLOR_GREEN"\n%s "ANSI_COLOR_RESET,prompt);
        scanf("%[^\n]", input_string);
        getchar();
        if(strncmp(input_string, "PS1=", 4) == 0)
        {
            strncpy(str, input_string + 4, sizeof(str) - 1);
            str[sizeof(str) - 1] = '\0';
            if(strchr(str, ' ') != NULL)
            {
                int len = strlen(str);
                if(str[len - 1] == ' ' && str[0] != ' ')
                {
                    strcpy(prompt, str);
                }
                else
                {
                    printf("%s command not found\n", str);
                }
            }
            else
            {
                strcpy(prompt, str);
            }
        }
        else
        {
            command = get_command(input_string);
            int type = check_command_type(command);
            
            //printf("%d ", type);
            if(type == BUILTIN)
            {
                execute_internal_commands(input_string);
            }
            else
            {
                pid = fork();
                if(pid > 0)
                {
                    waitpid(pid, &status, WUNTRACED);
                    pid = 0;
                }
                else if(pid == 0)
                {
                    signal(SIGINT, SIG_DFL);
                    signal(SIGTSTP, SIG_DFL);
                    execute_external_commands(input_string);
                    exit(0);
                }
            }
        
        }
    }
}

void signal_handler(int signum)
{
    //Slist *head = NULL;
    if(signum == SIGINT)
    {
        if(pid == 0)
        {        
            printf(ANSI_COLOR_GREEN"\n%s"ANSI_COLOR_RESET,prompt);
            fflush(stdout);
        }
    }
    else if(signum == SIGTSTP)
    {
        if(pid == 0)
        {
            printf(ANSI_COLOR_GREEN"\n%s"ANSI_COLOR_RESET,prompt);
            fflush(stdout);
        }
        else
        {
            if(insert_at_first(&head, pid, command) == -1)
            {
                //printf("Info : Insertion Failure\n");
            }
            if(signum == SIGCHLD)
            {
                waitpid(-1, &status, WNOHANG);
            }
        }
    }
}

int insert_at_first(Slist **head, data_t data, char comnd[30])
{
	Slist *new =(Slist *) malloc(sizeof(Slist));
    if(new == NULL)
    {
        return FAILURE;
    }
    new -> pid = data;
    strcpy(new -> comd, comnd);
    new -> link = NULL;
    if(*head == NULL)
    {
        *head = new;
        return SUCCESS;
    }
    else
    {
        new -> link = *head;
        *head = new;
    }
    return SUCCESS;
}

int sl_delete_first(Slist **head)
{
    if(*head == NULL)
    {
        return FAILURE;
    }
    Slist *temp = *head;
    *head = temp -> link;
    free(temp);
    return SUCCESS;  
}

void print_list(Slist *head)
{
	if (head == NULL)
	{
		//printf("INFO : List is empty\n");
	}
    else
    {
	    while (head)		
	    {
		    printf("%s %d \n", head -> comd, head -> pid);
		    head = head -> link; 
	    }
    }
}

