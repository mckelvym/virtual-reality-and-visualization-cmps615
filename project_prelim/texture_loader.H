// Class    	: CMPS515
// Assignment	: 3
// Name & CLID	: Mark McKelvy (jmm0468)

#ifndef TEXTURE_LOADER_H
#define TEXTURE_LOADER_H

#include <GL/glut.h>

class texture_loader_t
{
public:
	texture_loader_t ();
	bool load_image (const char *filename, GLuint &texture_id);
private:
	bool load_ppm (const char *filename, unsigned *image_width,
		       unsigned *image_height, unsigned char **image_data);
	GLuint bind_texture (const unsigned char *image_data,
			     unsigned image_width, unsigned image_height);
};

#endif
