#include "../include/cub3d.h"

/*
ALL ELEMENT CAN BE RANDOM EXEPT THE MAP SO WHEN WE REACH THE MAP EVERYTHING SHOULD BE THERE PARCED
*/

#include "cub3d.h"
#include <stdio.h> // only for testing

void    print_map(t_cub3d *cub3d)
{
    int i = 0;

    printf("=== Map ===\n");
    if (!cub3d->map)
    {
        printf("(no map loaded)\n");
        return;
    }
    while (cub3d->map[i])
    {
        printf("%s", cub3d->map[i]);  // map[i] already includes '\n'
        i++;
    }
    printf("\n==========================\n");
}

void    print_information(t_cub3d *cub3d)
{
    printf("=== Parsed Information ===\n");
    printf("NO: %s\n", cub3d->no ? cub3d->no : "(missing)");
    printf("SO: %s\n", cub3d->so ? cub3d->so : "(missing)");
    printf("WE: %s\n", cub3d->we ? cub3d->we : "(missing)");
    printf("EA: %s\n", cub3d->ea ? cub3d->ea : "(missing)");
    printf("F : %s\n", cub3d->f  ? cub3d->f  : "(missing)");
    printf("C : %s\n", cub3d->c  ? cub3d->c  : "(missing)");
    printf("==========================\n");
	print_map(cub3d);
}

static int	is_identifier(char *line, char *id)
{
	int i;

	i = 0;
	while (id[i] && line[i] == id[i])
		i++;
	if (id[i] == '\0' && (line[i] == ' ' || line[i] == '\t'))
		return (1);
	return (0);
}

static void	save_identifier(t_cub3d *cub3d, char *line)
{
	if (is_identifier(line, "NO") && !cub3d->no)
		cub3d->no = ft_strdup(line + 2);
	else if (is_identifier(line, "SO") && !cub3d->so)
		cub3d->so = ft_strdup(line + 2);
	else if (is_identifier(line, "WE") && !cub3d->we)
		cub3d->we = ft_strdup(line + 2);
	else if (is_identifier(line, "EA") && !cub3d->ea)
		cub3d->ea = ft_strdup(line + 2);
	else if (is_identifier(line, "F") && !cub3d->f)
		cub3d->f = ft_strdup(line + 1);
	else if (is_identifier(line, "C") && !cub3d->c)
		cub3d->c = ft_strdup(line + 1);
	else
		error("Duplicate or invalid identifier in .cub file", 67, cub3d);
}


void	fill_information(t_cub3d *cub3d)
{
	char	*line;
	int		found;
	int		i;
	// int j;

	i = 0;
	found = 0;
    // line = get_next_line(cub3d->fd_cub);
	while (line)
	{
		if (*line == '\n') // skip empty lines
		{
			free(line);
			continue;
		}
		save_identifier(cub3d, line);
		free(line);
		found++;
        line = get_next_line(cub3d->fd_cub);
		if (!line || *line == '1' || *line == '0' || *line == ' ')
			break ;
	}
	if (found < 6)
	{
		free(line);
		error("Missing one or more identifiers (NO, SO, WE, EA, F, C)", 68, cub3d);
	}
	if (!line || (*line != '1' && *line != '0' && *line != ' '))
	{
		free(line);
		error("Missing the map or invalid map", 68, cub3d);
	}
	free(line);
	// i = 0;
	// j = 0;
	// cub3d->map = malloc(sizeof(char *) * 2);
	// char	**new;
	// new = NULL;
	// while (line)
	// {
	// 	if (*line == '\n') // empty line inside map = invalid
	// 		error("Invalid empty line inside map", 68, cub3d);
	// 	cub3d->map[i] = ft_strdup(line); // duplicate before freeing
	// 	cub3d->map[i + 1] = NULL;
	// 	free(line);
	// 	i++;
	// 	line = get_next_line(cub3d->fd_cub);
	// 	if (line)
	// 	{
	// 		j = 0;
	// 		while (cub3d->map[j])
	// 			j++;
	// 		new = malloc(sizeof(char *) * (j + 2)); // new and NULL;q
	// 		j = 0;
	// 		while (cub3d->map[j])
	// 		{
	// 			new[j] = ft_strdup(cub3d->map[j]);
	// 			j++;
	// 		}
	// 		new[j] = NULL;
	// 		while (cub3d->map[j])
	// 		{
	// 			free(cub3d->map[j]);
	// 			j++;
	// 		}
	// 		free(cub3d->map);
	// 		cub3d->map = new;
	// 	}
	// 	else
	// 	{
	// 		cub3d->map[i] = NULL; // end marker
	// 		break;
	// 	}
	// }
}


void    check_name(t_cub3d  *cub3d)
{
    int len;
    char *filename = cub3d->filename;

    if (!filename)
        error("No filename provided", 65, cub3d);
    len = ft_strlen(filename);
    if (len < 5 || filename[len - 4] != '.' 
        || filename[len - 3] != 'c'
        || filename[len - 2] != 'u'
        || filename[len - 1] != 'b')
        error("Invalid file name. Must end with .cub", 65, cub3d);
}

void flood_fill(char **map, int x, int y, int *valid)
{
    if (!map[y] || !map[y][x] || map[y][x] == ' ')
    {
        *valid = 0; // reached outside → invalid
        return;
    }
    if (map[y][x] == '1' || map[y][x] == 'F') // wall or already visited
        return;
    map[y][x] = 'F'; // mark as visited
    flood_fill(map, x + 1, y, valid);
    flood_fill(map, x - 1, y, valid);
    flood_fill(map, x, y + 1, valid);
    flood_fill(map, x, y - 1, valid);
}

void check_closed_map(char **map, int player_x, int player_y, t_cub3d *cub3d)
{
	char **copy;
    int valid = 1;
	int j;
	int i;

    // copy map so we don't overwrite original
	i = 0;
	j = 0;
	copy = malloc(sizeof(char *) * (i + 1));
	// if (!copy)
	// 	error()
    while (map[i])
        i++;
    while (j < i)
	{
        copy[j] = ft_strdup(map[j]);
		j++;
	}
    copy[i] = NULL;
    flood_fill(copy, player_x, player_y, &valid);
    while (j < i)
	{
        free(copy[j]);
		j++;
	}
    free(copy);
    if (!valid)
        error("Map is not closed", 65, cub3d);
}

void find_player(char **map, int *px, int *py, t_cub3d *cub3d)
{
    int y = 0;
    int found = 0;
    while (map[y])
    {
        int x = 0;
        while (map[y][x])
        {
            if (map[y][x] == 'N' || map[y][x] == 'S' ||
                map[y][x] == 'E' || map[y][x] == 'W')
            {
                if (found)
                    error("Multiple player positions", 65, cub3d);
                *px = x;
                *py = y;
                found = 1;
            }
            x++;
        }
        y++;
    }
    if (!found)
        error("No player found in map", 65, cub3d);
}

void check_map(t_cub3d *cub3d)
{
    int player_x, player_y;

    if (!cub3d->map)
        error("No map found", 65, cub3d);
    find_player(cub3d->map, &player_x, &player_y, cub3d);
    check_closed_map(cub3d->map, player_x, player_y, cub3d);
}


void    main_parce(t_cub3d  *cub3d)
{
    check_name(cub3d);
    cub3d->fd_cub = open(cub3d->filename, O_RDONLY);
    if (0 > cub3d->fd_cub)
        error("Cannot open input (file not found / permission denied)", 66, cub3d);
    fill_information(cub3d);
	// print_information(cub3d);
	// check_map(cub3d);
	ahasna(cub3d);
	// exit((0));
    // check_texture();
    // check_map();
}