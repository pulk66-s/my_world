#include <stdio.h>
#include <stdlib.h>

#define GRAMMAR_FILE "cc.grammar"

static char *read_grammar(void)
{
    int fd = open(GRAMMAR_FILE);
}

int main(int ac, char **av)
{
    char *buffer = read_grammar();
    return 0;
}
