/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_main.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: atrombel <atrombel@student.42lausanne.c    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/09/19 13:47:29 by atrombel          #+#    #+#             */
/*   Updated: 2026/12/20 17:48:07 by atrombel         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3D.h"
#include "atrombel.h"

void	convert_rgb_colors(t_data* data)
{
	data->id.floor_color = (data->id.f[0] * 256 * 256) + (data->id.f[1] * 256) + data->id.f[2];
	data->id.ceiling_color = (data->id.c[0] * 256 * 256) + (data->id.c[1] * 256) + data->id.c[2];
}
// }
//parser_map_file_type_check check if map file is .cub or not
//parser_map_open_check use fonction "open" to check wether the file is valid,if valid it stores it in the int map_fd;
//parser_map_check "NO SO WE EA and color F and C" if ok in the file
// and it stores the map in data->map.map_save which is a char	**map_save;
int	parser_main(t_data *data, char *path_to_map, int argc)
{
	if (arguments_nbr_check(argc) == 1)
		return (1);
	if (parser_file_type_check(path_to_map) == 1)
		return (1);
	if (parser_map_open_check(path_to_map, data) == 1)
		return (1);
	if (parser_identifier_check(data) == 1)
		return (1);
	if (parser_map_check(data) == 1)
		return (1);
	convert_rgb_colors(data);
	return (0);
}
