/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abenrach <abenrach@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 17:22:47 by abenrach          #+#    #+#             */
/*   Updated: 2026/12/17 14:23:16 by abenrach         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <stdio.h>
#include <stdlib.h>

typedef struct  s_bsq
{
    int     **grid;
    int     row;
    int     col;
    char    empty;
    char    obs;
    char    full;
}   t_bsq;

int fill_grid(t_bsq *data, FILE *file)
{
    char    *line = NULL;
    size_t  size = 0;
    ssize_t n = getline(&line, &size, file);
    if (n < 5)
    {
        fprintf(stderr, "Error: First line not found");
        return (1);
    }
    if (line[n - 1] != '\n')
    {
        fprintf(stderr, "Error: Grid not found");
        return (1);
    }
    long row = 0;
    for (ssize_t i = 0; i < n - 4; i++)
    {
        if (line[i] < '0' || line[i] > '9')
        {
            fprintf(stderr, "Error: Row not valid\n");
            return (1);
        }
        row = (row * 10) + (line[i] - '0');
        if (row > 2147483647)
        {
            fprintf(stderr, "Error: row overflow\n");
            return (1);
        }
    }
    data->row = (int)row;
    data->empty = line[n - 4];
    data->obs = line[n - 3];
    data->full = line[n - 2];
    if (data->empty < 32 || data->empty > 126 || data->obs < 32 || data->obs > 126 || data->full < 32 || data->full >126)
    {
        fprintf(stderr, "Error: Caracter no printable\n");
        return (1);
    }
    if (data->empty == data->obs || data->empty == data->full || data->obs == data->full)
    {
        fprintf(stderr, "Error: Caracter no printable\n");
        return (1);
    }
    if ((n = getline(&line, &size, file)) <= 0)
    {
        fprintf(stderr, "Error: Row not valid in grid\n");
        return (1);
    }
    if (data->row <= 0)
        return (1);
    if (line[n - 1] == '\n')
        n -= 1;
    data->col = n;
    data->grid = (int **)malloc(sizeof(int *) * data->row);
    if (data->grid == NULL)
    {
        fprintf(stderr, "Error: Malloc grid fail\n");
        return (1);
    }
    data->grid[0] = (int *)malloc(sizeof(int) * data->col);
    if (data->grid[0] == NULL)
    {
        fprintf(stderr, "Error: Malloc grid fail\n");
        return (1);
    }
    for (int i = 0; i < data->col; i++)
    {
        if (line[i] != data->empty && line[i] != data->obs)
        {
            fprintf(stderr, "Error: Not valid caractere in grid\n");
            return (1);
        }
        else if (line[i] == data->empty)
            data->grid[0][i] = 1;
        else if (line[i] == data->obs)
            data->grid[0][i] = 0;
    }
    for (int i = 1; i < data->row; i++)
    {
        if ((n = getline(&line, &size, file)) <= 0)
        {
            fprintf(stderr, "Error: Row not valid in grid\n");
            return (1);
        }
        if (line[n - 1] == '\n')
            n -= 1;
        if (data->col != n)
        {
            fprintf(stderr, "Error: Not valid col\n");
            return (1);
        }
        data->grid[i] = (int *)malloc(sizeof(int) * data->col);
        if (data->grid[i] == NULL)
        {
            fprintf(stderr, "Error: Malloc grid fail\n");
            return (1);
        }
        for (int j = 0; j < data->col; j++)
        {
            if (line[j] != data->empty && line[j] != data->obs)
            {
                fprintf(stderr, "Error: Not valid caractere in grid\n");
                return (1);
            }
            else if (line[j] == data->empty)
                data->grid[i][j] = 1;
            else if (line[j] == data->obs)
                data->grid[i][j] = 0;
        }
    }
    return (0);
}

int main(int ac, char **av)
{
    if (ac != 2)
    {
        printf("Pas le bon nombre d'argument\n");
        return (1);
    }
    FILE    *file = fopen(av[1], "r");
    t_bsq   *data;
    data = (t_bsq *)malloc(sizeof(t_bsq));
    if (data == NULL)
    {
        fprintf(stderr, "Error: Malloc data fail\n");
        return (1);
    }
    if (file == NULL)
    {
        printf("Error: open file\n");
        return (1);
    }
    if (fill_grid(data, file))
    {
        if (fclose(file) != 0)
            printf("Error: close file\n");
        free(data);
        return (1);
    }
    return (0);
}