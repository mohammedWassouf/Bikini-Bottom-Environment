#include "Common.h"
#include "Textures.h"
#include "WorldConfig.h"

void TextureLibrary::LoadAll()
{
	LoadOrBuild(sand, "sand", PATTERN_SAND);
	LoadOrBuild(road, "road", PATTERN_COBBLE);
	LoadOrBuild(yard, "yard", PATTERN_YARD);

	// [ADDED] sea port (a plain colour is used if the file is missing)
	if (!TryLoad(darkWood, "darkWood")) darkWood.BuildColorTexture(120, 78, 45);
	if (!TryLoad(sea, "water"));          // sea.BuildColorTexture(0, 0, 0);
}

bool TextureLibrary::TryLoad(GLTexture& tex, const char* baseName)
{
	const char* extensions[2] = { ".bmp", ".tga" };

	for (int i = 0; i < 2; i++)
	{
		char path[256];
		sprintf(path, "%s%s%s", TEXTURE_DIR, baseName, extensions[i]);

		// The lecture loader crashes on a missing file, so we check first.
		FILE* file = fopen(path, "rb");
		if (file != NULL)
		{
			fclose(file);
			tex.Load(path);
			return true;
		}
	}
	return false;
}

void TextureLibrary::LoadOrBuild(GLTexture& tex, const char* baseName, Pattern fallback)
{
	if (!TryLoad(tex, baseName))
		BuildPattern(tex, fallback);
}

// ---------------------------------------------------------------------------
// Fallback textures made in code (128 x 128, they tile without seams)
// ---------------------------------------------------------------------------

static void PutPixel(unsigned char* pixels, int size, int x, int y, float r, float g, float b)
{
	if (r > 255.0f) r = 255.0f;
	if (g > 255.0f) g = 255.0f;
	if (b > 255.0f) b = 255.0f;

	unsigned char* p = pixels + (y * size + x) * 3;
	p[0] = (unsigned char)r;
	p[1] = (unsigned char)g;
	p[2] = (unsigned char)b;
}

void TextureLibrary::BuildPattern(GLTexture& tex, Pattern pattern)
{
	const int SIZE = 128;
	static unsigned char pixels[128 * 128 * 3];

	srand(12345);		// same random dots every run

	for (int y = 0; y < SIZE; y++)
	{
		for (int x = 0; x < SIZE; x++)
		{
			float u = x / (float)SIZE;
			float v = y / (float)SIZE;

			if (pattern == PATTERN_SAND)
			{
				// warm yellow sand with soft ripples and a few dark / light specks
				float ripple = 0.5f + 0.5f * sinf(6.2832f * (u * 2.0f + 0.12f * sinf(6.2832f * v * 2.0f)));
				float shade = 0.93f + 0.07f * ripple;

				int dice = rand() % 100;
				if (dice < 3)       shade *= 0.80f;
				else if (dice < 5)  shade *= 1.06f;

				PutPixel(pixels, SIZE, x, y, 242 * shade, 214 * shade, 140 * shade);
			}
			else if (pattern == PATTERN_COBBLE)
			{
				// grey-blue cobblestones: 8 rows, 4 stones per row, every second row shifted
				int row = y / 16;
				int shiftedX = (x + (row % 2) * 16) % SIZE;
				int col = shiftedX / 32;
				int localX = shiftedX % 32;
				int localY = y % 16;

				if (localX < 2 || localY < 2)
				{
					PutPixel(pixels, SIZE, x, y, 105, 108, 128);		// mortar
				}
				else
				{
					float tone = 1.0f + ((row * 7 + col * 13) % 5) * 0.03f - 0.05f;
					PutPixel(pixels, SIZE, x, y, 168 * tone, 172 * tone, 192 * tone);
				}
			}
			else
			{
				// light sea-grass coloured yard with darker blades
				float shade = 1.0f;
				int dice = rand() % 100;
				if (dice < 6)       shade = 0.78f;
				else if (dice < 9)  shade = 1.08f;

				PutPixel(pixels, SIZE, x, y, 188 * shade, 216 * shade, 128 * shade);
			}
		}
	}

	// Upload it exactly like the lecture GLTexture class does
	glGenTextures(1, &tex.texture[0]);
	glBindTexture(GL_TEXTURE_2D, tex.texture[0]);
	glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
	gluBuild2DMipmaps(GL_TEXTURE_2D, 3, SIZE, SIZE, GL_RGB, GL_UNSIGNED_BYTE, pixels);

	tex.width = SIZE;
	tex.height = SIZE;
}
