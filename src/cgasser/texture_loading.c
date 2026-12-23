
#include "cgasser.h"
#include "atrombel.h"

int	load_texture(void *mlx_ptr, char *path, t_img *texture)
{
	texture->ptr = mlx_xpm_file_to_image(mlx_ptr,
			path, &texture->wh, &texture->ht);
	if (texture->ptr == NULL)
		return (1);
	texture->addr = mlx_get_data_addr(texture->ptr,
			&texture->bpp, &texture->sl, &texture->en);
	if (texture->addr == NULL)
		return (1);
	// printf("texture->addr = %p\n", (void *)texture->addr);
	// printf("texture->ptr = %p\n", texture->ptr);
	return (0);
}

int	texture_loading(t_data *data)
{
	if (load_texture(data->display.mlx_ptr,
			data->id.no_path, &data->display.tex_north))
		return (1);
	if (load_texture(data->display.mlx_ptr,
			data->id.so_path, &data->display.tex_south))
		return (1);
	if (load_texture(data->display.mlx_ptr,
			data->id.ea_path, &data->display.tex_east))
		return (1);
	if (load_texture(data->display.mlx_ptr,
			data->id.we_path, &data->display.tex_west))
		return (1);
	return (0);
}
