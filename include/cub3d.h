#ifndef CUB3D_H
#define CUB3D_H

#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <fcntl.h>
// #include "../minilibx/mlx.h"
#include "../libft/libft.h"
#define WEDTH  1000
#define HIGTH   1000

typedef struct s_mlx
{
    void    *mlx;
    void    *win;
}t_mlx;

typedef struct s_cub3d
{
    t_mlx  mlx;
    char    *filename;
    int     fd_cub;
    char    **map;
    char    *no;
    char    *so;
    char    *we;
    char    *ea;
    char    *c;
    char    *f;
}t_cub3d;

void    error(char  *error,int  exitcode, t_cub3d   *cub3d);
void    main_parce(t_cub3d  *cub3d);
void    ahasna(t_cub3d   *cub3d);
void    free_array(char **array);

#endif