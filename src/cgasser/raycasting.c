
#include "cgasser.h"
#include "atrombel.h"

// just to visually see the rays
void	draw_ray(t_data *data, double dist_wall)
{
	int	start_x;
	int	start_y;
	int	end_x;
	int	end_y;

	start_x = (int)(data->player.x * data->display.scale);
	start_y = (int)(data->player.y * data->display.scale);

	end_x = start_x
		+ (int)(cos(data->ray.angle_abs) * dist_wall * data->display.scale);
	end_y = start_y
		+ (int)(sin(data->ray.angle_abs) * dist_wall * data->display.scale);
	ft_draw_line(&data->display.frame,
		start_x, start_y, end_x, end_y, YELLOW);
	return ;
}

t_img	*select_texture(t_data *data)
{
	if (data->ray.hit_side == NORTH)
		return (&data->display.tex_north);
	else if (data->ray.hit_side == SOUTH)
		return (&data->display.tex_south);
	else if (data->ray.hit_side == EAST)
		return (&data->display.tex_east);
	else
		return (&data->display.tex_west);
}

// Calculates the exact wall intersection coordinates in map units.
void	calculate_hit_point(t_data *data)
{
	data->ray.hit_x = cos(data->ray.angle_abs) * data->render.dist_wall + data->ray.x;
	data->ray.hit_y = sin(data->ray.angle_abs) * data->render.dist_wall + data->ray.y;
}

void	calculate_texture_x(t_data *data, t_img *texture)
{
	if (data->ray.hit_side == NORTH || data->ray.hit_side == SOUTH)
		data->ray.texture_x =
			(data->ray.hit_x - (int)data->ray.hit_x) * texture->wh;
	else
		data->ray.texture_x =
			(data->ray.hit_y - (int)data->ray.hit_y) * texture->wh;
}

//t_img	*texture; Pointer to the texture of the wall face hit by the current ray
int raycasting_main(t_data* data)
{
	t_img	*texture;

	data->ray.angle_rel = -1 * (FOV / 2);
	data->render.nbr_ray = RAY_COUNT;
	data->render.k = (WIN_WIDTH / 2) / (tan(FOV / 2));
	while (data->render.nbr_ray > 0)
	{
		raycasting_init(data);
		data->render.dist_wall = ray_dda(&data->ray, &data->map);
		calculate_hit_point(data);
		// draw_ray(data, data->render.dist_wall);// a delete maybe
		texture = select_texture(data);
		calculate_texture_x(data, texture);
		data->render.column_x = RAY_COUNT - data->render.nbr_ray;
		rendering_3d(data, texture);
		data->ray.angle_rel += ANGLE_INCREMENT;
		data->render.nbr_ray--;
	}
	return (0);
}
