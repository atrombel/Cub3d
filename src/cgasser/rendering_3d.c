
#include "cgasser.h"
#include "atrombel.h"


unsigned int ft_pixel_get_color(t_img *texture, int x, int y)
{
	if (x < 0 || x >=texture->wh || y < 0 || y >= texture->ht)
		return (0);
	return (*(unsigned int *)(texture->addr + x * (texture->bpp / 8) + y * texture->sl));
}

void	draw_floor_ceiling(t_data* data)
{
	if (data->render.start_y > 0)
		ft_draw_line(&data->display.frame, data->render.column_x, 0,
			data->render.column_x, data->render.start_y - 1 , data->id.ceiling_color);
	if ((data->render.end_y < WIN_HEIGHT - 1))
		ft_draw_line(&data->display.frame, data->render.column_x, data->render.end_y + 1,
			data->render.column_x, WIN_HEIGHT - 1, data->id.floor_color);
}
//double	texture_scale; Vertical texture scaling factor
void	draw_wall_column(t_data* data, t_img *texture, double texture_scale)
{
	int		y;
	int		texture_y;

	y = data->render.start_y;
	while (y <= data->render.end_y)
	{
		texture_y = (y - data->render.raw_start_y) * texture_scale;
		ft_pixel_put(&data->display.frame, data->render.column_x, y, ft_pixel_get_color(texture, data->ray.texture_x, texture_y));
		y++;
	}
}

void	wall_height_calculation(t_data* data)
{
	data->render.ratio = 1 / data->render.corrected_dist ;
	data->render.wall_height = data->render.ratio * data->render.k;
	data->render.raw_start_y = (WIN_HEIGHT / 2) - (data->render.wall_height / 2);
	data->render.end_y = (WIN_HEIGHT / 2) + (data->render.wall_height / 2);
	data->render.start_y = data->render.raw_start_y;
	if (data->render.start_y < 0)
		data->render.start_y = 0;
	if (data->render.end_y >= WIN_HEIGHT)
		data->render.end_y = WIN_HEIGHT - 1;
}

// void	print_value(t_data* data)
// {
// 	printf("render.nbr_ray = %d\n", data->render.nbr_ray);
// 	printf("render.column_x = %d\n", data->render.column_x);
// 	printf("render.dist_wall = %f\n", data->render.dist_wall);
// 	printf("render.k = %f\n", data->render.k);
// 	printf("render.ratio = %f\n", data->render.ratio);
// 	printf("render.wall_height = %f\n", data->render.wall_height);
// 	printf("render.start_y = %d\n", data->render.start_y);
// 	printf("render.end_y = %d\n", data->render.end_y);
// }

// 	int	texture_y;  Vertical pixel index in the selected texture
void	rendering_3d(t_data *data, t_img	*texture)
{
	double	texture_scale;

	data->render.corrected_dist = cos(data->ray.angle_rel) * data->render.dist_wall;
	wall_height_calculation(data);
	texture_scale = texture->ht / data->render.wall_height;

	//print_value(data);
	draw_floor_ceiling(data);
	draw_wall_column(data, texture, texture_scale);
}
