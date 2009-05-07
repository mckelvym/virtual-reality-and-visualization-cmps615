// Mark McKelvy (jmm0468)
// CMPS615

#include <cstdio>
#include "texture_loader.H"

using namespace std;

texture_loader_t::texture_loader_t ()
{
	printf("NEW TEXTURE LOADER..\n");
}

bool texture_loader_t::load_image (const char *filename, GLuint &texture_id)
{
	printf("LOAD IMAGE..\n");
	unsigned w, h;
	unsigned char *data;
	texture_id = 0;
	if (!load_ppm (filename, &w, &h, &data))
		return false;
	texture_id = bind_texture (data, w, h);
	return true;
}

bool texture_loader_t::load_ppm (const char *filename, unsigned *image_width,
				 unsigned *image_height, unsigned char **image_data)
{
	printf("LOAD PPM..\n");
        FILE *fp;
        int color_max = 0;
        char P, num;
        char read_str[1000];
        unsigned long counter = 0;
        unsigned int val;

		printf("FOPEN..\n");
        // open file
	if (!(fp = fopen (filename, "r")))
	{
		fprintf (stderr,
			 "Error: Couldn't open file for reading.\n");
		return false;
	}

        // get type of PPM image.
        fscanf (fp, "%c%c\n", &P, &num);
        if ((P != 'P') || (num != '3'))
        {
                fprintf (stderr,
			 "Error: can't load this format ppm.\n");
		fclose (fp);
		return false;
        }

        // discard comments in ppm
        do
                fgets (read_str, 999, fp);
        while (read_str[0] == '#' || (read_str[0] == '/' &&
				      (read_str[1] == '/' ||
				       read_str[1] == '*')));

        // get width and height of ppm image
        if (sscanf (read_str, "%d%d", image_width, image_height) != 2)
	{
		fprintf (stderr,
			 "Error: couldn't read image dimensions.\n");
		fclose (fp);
		return false;
	}

        // get max color value
        fgets (read_str, 999, fp);
        if (sscanf (read_str, "%d", &color_max) != 1)
	{
		fprintf (stderr,
			 "Error: couldn't read max color value.\n");
		fclose (fp);
		return false;
	}

	// allocate space for texture
	image_data[0] = new unsigned char[(*image_width) * (*image_height) * 3];

        // read in texture data
        while (!feof (fp) && counter < ((*image_width) * (*image_height) * 3))
        {
                // stored as contiguous sets of rgb values
                fscanf (fp, "%u", &val); // read in a color value
                if (!feof (fp))
                {
                        image_data[0][counter] = (char) val; // store in data array
                        counter++;
                }
        }
        fclose (fp);
		printf("GOT ALL TEXTURE DATA\n");
        return true;
}

GLuint texture_loader_t::bind_texture (const unsigned char *image_data,
				       unsigned image_width, unsigned image_height)
{
        static GLuint texture;

        // describe how data will be stored in memory
        glPixelStorei (GL_UNPACK_ALIGNMENT, 1);

        // generate a new "texture object" and select it for setup
        glGenTextures (1, &texture);
        glBindTexture (GL_TEXTURE_2D, texture);

        // describe the image to the graphics system as a texture map
        glTexImage2D (GL_TEXTURE_2D, 0, GL_RGB, image_width, image_height, 0,
                      GL_RGB, GL_UNSIGNED_BYTE, image_data);

        // select methods for scaling a texture region to a pixel
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri (GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);

        // select the method for combining texture color with the lighting equation
        // (look up the third parameter)
        glTexEnvf (GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

	return texture;
}
