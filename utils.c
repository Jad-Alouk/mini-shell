#include "commons.h"
#include "tools.h"

// Internals
int shell_cd(char **args)
{
    if (args[1] == NULL)
    {
        fprintf(stderr, "minishell: expected argument to \"cd\".\n");
    }
    else
    {
        if (chdir(args[1]) != 0)
        {
            perror("minishell: failed to cd.\n");
        }
    }

    return 1;
}

int shell_help(char **args)
{
    (void)args;
    printf("nigga.\n");
    return 1;
}

int shell_exit(char **args)
{
    (void)args;
    return 0;
}

char *internals_str[] = {"cd", "help", "exit"};

int (*internals_func[])(char **) = {
    &shell_cd,
    &shell_help,
    &shell_exit};

int internals_cnt()
{
    return sizeof(internals_str) / sizeof(char *);
}

// Shell
int shell_run(char **args)
{
    pid_t pid = _fork();
    int status;

    if (pid == 0)
    {
        if (execvp(args[0], args) == -1)
        {
            perror("minishell: failed to execute args.\n");
        }

        exit(EXIT_FAILURE);
    }
    else
    {
        do
        {
            waitpid(pid, &status, WUNTRACED);
        } while (!WIFEXITED(status) && !WIFSIGNALED(status));
    }

    return 1;
}

int shell_exec(char **args)
{
    if (args[0] == NULL)
        return 1;

    for (int i = 0; i < internals_cnt(); i++)
    {
        if (strcmp(args[0], internals_str[i]) == 0)
        {
            return (*internals_func[i])(args);
        }
    }

    return shell_run(args);
}

void shell_loop(void)
{
    char *line;
    char **args;
    int status;

    do
    {
        printf("> ");
        line = line_reader();
        args = line_splitter(line);
        status = shell_exec(args);

        free(line);
        free(args);
    } while (status);
}
