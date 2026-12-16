/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 17:22:47 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/16 11:29:07 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

typedef struct  s_bsq
{
    char    **grid;
    int     row;
    int     col;
    char    empty;
    char    obs;
    char    full;
}   t_bsq;

int fill_grid(bsq *data, FILE *file)
{
    char    *line = NULL;
    size_t  size = 0;
    ssize_t n = getline(&line, &size, file);
    if (n == 0)
    {
        fprinf(stderr, "Error: First line not found")
        return (1);
    }
    if (line[n - 1] != '\n')
    {
        fprintf(stderr, "Error: Grid not found");
        return (1);
    }
    long row;
    for (ssize_t i = 0; i < n - 4; i++)
    {
        if (line[i] < '0' || line[i] > '9')
        {
            fprint
        }
        data->row = (row * 10) + (line[i] - '0');
    }
    data->empty = line[n - 4];
    data->obs = line[n - 3];
    data->full = line[n - 2];
    if (data->empty < 32 || data->empty > 126 || data->obs < 32 || data->obs > 126 || data->full < 32 || data->full >126)
    {
        fprintf(stderr, "Error: Caracter no printable")
        return (1);
    }
    
}

int main(int ac, char **av)
{
    if (ac != 2)
    {
        printf("Pas le bon nombre d'argument\n");
        return (1);
    }
    FILE    *file = fopen(av[1], "r");
    if (file == NULL)
    {
        printf("Error: open file\n");
        return (1);
    }
    char *line = NULL;
    size_t  size = 0;
    size_t  len = 0;
    len = getline(&line, &size, file);
    if (line[len - 1] == '\n')
        len -= 1;
    printf("Cette ligne a %zu caractere et le contenu de cette ligne est %s\n", len, line);
    if (fclose(file) != 0)
    {
        printf("Error: close file");
        return (1);
    }
    if (fill_grid(t_bsq *bsq, FILE *file))
    {
        if (fclose(file) != 0)
            printf("Error: close file");
        free(bsq);
        return (1);
    }
    return (0);
}