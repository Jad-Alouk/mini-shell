#include "commons.h"

void *_malloc(size_t sz)
{
    void *mem = malloc(sz);

    if (mem == NULL)
    {
        fprintf(stderr, "minishell: failed to allocate memory\n.");
        exit(EXIT_FAILURE);
    }

    return mem;
}

void *_realloc(void *mem, size_t sz)
{
    void *new_mem = realloc(mem, sz);

    if (new_mem == NULL)
    {
        fprintf(stderr, "minishell: failed to allocate memory\n.");
        exit(EXIT_FAILURE);
    }

    return new_mem;
}

pid_t _fork()
{
    pid_t pid = fork();

    if (pid < 0)
    {
        perror("minishell: internal failure.\n");
        exit(EXIT_FAILURE);
    }

    return pid;
}

char *line_reader(void)
{
    size_t bufsz = STD_BUFSZ;
    size_t pos = 0;

    char *buf = _malloc(sizeof(char) * bufsz);
    int c;

    while (1)
    {
        c = getchar();

        if (c == EOF || c == '\n')
        {
            buf[pos] = '\0';
            return buf;
        }
        else
        {
            buf[pos] = c;
        }

        pos++;

        if (pos >= bufsz)
        {
            bufsz += STD_BUFSZ;
            buf = _realloc(buf, bufsz);
        }
    }
}

char **line_splitter(char *line)
{
    size_t tok_cnt = TOK_BUFSZ;
    size_t pos = 0;

    char **tokens = _malloc(tok_cnt * sizeof(char *));
    char *token = strtok(line, TOK_DELIM);

    while (token != NULL)
    {
        tokens[pos++] = token;

        if (pos >= tok_cnt)
        {
            tok_cnt += TOK_BUFSZ;
            tokens = _realloc(tokens, tok_cnt * sizeof(char *));
        }

        token = strtok(NULL, TOK_DELIM);
    }

    tokens[pos] = NULL;
    return tokens;
}
