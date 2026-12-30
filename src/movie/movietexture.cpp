#include "decls.h"
extern unsigned int _st_d3d_width_;
extern unsigned int _st_d3d_height_;
extern class Magic::RenderCore::Texture *g_pMovieTexture;
extern class Magic::MEDIA::MC_MovieSystem *g_pMovieSystem;

// FUNCTION: SADX 0x0061fb10
class Magic::MEDIA::MC_MovieSystem *G_GetMovieSystem()
{
	return g_pMovieSystem;
}

// STUB: SADX 0x0061fb20
int PlayDShowTextureRenderer()
{
	return (int)0;
}

// STUB: SADX 0x0061fba0
int CheckMovieStatus()
{
	return (int)0;
}

// STUB: SADX 0x0061fbf0
int GetNJTexture()
{
	return (int)0;
}

// FUNCTION: SADX 0x0061fc20
void DrawMovieTex(int max_width, int max_height)
{
	if (g_pMovieTexture != 0)
	{
		RenderTexture(0, 0, _st_d3d_width_, _st_d3d_height_, 0.9f, g_pMovieTexture, 0.0f, 0.0f, 1.0f, 1.0f, -1);
	}
}
