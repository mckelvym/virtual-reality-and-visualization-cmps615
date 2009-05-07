// Mark McKelvy (jmm0468)
// CMPS615

/*
  From CajunBot visualizer source code: 2009-04-22.  Unedited. Original header below:

  Model.cpp

  Abstract base class for a model. The specific extended class will
  render the given model.

  Author:       Brett Porter
  Email: brettporter@yahoo.com
  Website: http://www.geocities.com/brettporter/
  Copyright (C)2000, Brett Porter. All Rights Reserved.

  This file may be used only as long as this copyright notice remains intact.
*/

#include "model.H"
#include <cstring>

Model::Model()
{
        m_numMeshes = 0;
        m_pMeshes = NULL;
        m_numMaterials = 0;
        m_pMaterials = NULL;
        m_numTriangles = 0;
        m_pTriangles = NULL;
        m_numVertices = 0;
        m_pVertices = NULL;
        progname = "model";
}

Model::~Model()
{
        int i;
        for ( i = 0; i < m_numMeshes; i++ )
                delete[] m_pMeshes[i].m_pTriangleIndices;
        for ( i = 0; i < m_numMaterials; i++ )
                delete[] m_pMaterials[i].m_pTextureFilename;

        m_numMeshes = 0;
        if ( m_pMeshes != NULL )
        {
                delete[] m_pMeshes;
                m_pMeshes = NULL;
        }

        m_numMaterials = 0;
        if ( m_pMaterials != NULL )
        {
                delete[] m_pMaterials;
                m_pMaterials = NULL;
        }

        m_numTriangles = 0;
        if ( m_pTriangles != NULL )
        {
                delete[] m_pTriangles;
                m_pTriangles = NULL;
        }

        m_numVertices = 0;
        if ( m_pVertices != NULL )
        {
                delete[] m_pVertices;
                m_pVertices = NULL;
        }
}

void Model::Init ()
{
	reloadTextures();

#ifdef VR_JUGGLER
	*list_num = glGenLists (1);
        glNewList (*list_num, GL_COMPILE);
#else
	list_num = glGenLists (1);
        glNewList (list_num, GL_COMPILE);
#endif
        // Draw by group
        glColor3f (1.0, 1.0, 1.0);
        for ( int i = 0; i < m_numMeshes; i++ )
        {
                int materialIndex = m_pMeshes[i].m_materialIndex;
                if ( materialIndex >= 0 )
                {
                        glMaterialfv( GL_FRONT, GL_AMBIENT,
				      m_pMaterials[materialIndex].m_ambient );
                        glMaterialfv( GL_FRONT, GL_DIFFUSE,
				      m_pMaterials[materialIndex].m_diffuse );
                        glMaterialfv( GL_FRONT, GL_SPECULAR,
				      m_pMaterials[materialIndex].m_specular );
                        glMaterialfv( GL_FRONT, GL_EMISSION,
				      m_pMaterials[materialIndex].m_emissive );
                        glMaterialf( GL_FRONT, GL_SHININESS,
				     m_pMaterials[materialIndex].m_shininess );

			GLuint tex_id = 0;
#ifdef VR_JUGGLER
			tex_id = *m_pMaterials[materialIndex].m_texture;
#else
			tex_id = m_pMaterials[materialIndex].m_texture;
#endif
			if (tex_id > 0)
                        {
                                glBindTexture (GL_TEXTURE_2D, tex_id);
				glEnable( GL_TEXTURE_2D );
                        }
                        else
                                glDisable( GL_TEXTURE_2D );
                }
                else
                        glDisable( GL_TEXTURE_2D );

                glBegin( GL_TRIANGLES );
                {
                        for ( int j = 0; j < m_pMeshes[i].m_numTriangles; j++ )
                        {
                                int triangleIndex =
					m_pMeshes[i].m_pTriangleIndices[j];
                                const Triangle* pTri =
					&m_pTriangles[triangleIndex];

                                for ( int k = 0; k < 3; k++ )
                                {
                                        int index = pTri->m_vertexIndices[k];
                                        glNormal3fv( pTri->m_vertexNormals[k] );
                                        glTexCoord2f( pTri->m_s[k],
						      pTri->m_t[k] );
                                        glVertex3fv(
						m_pVertices[index].m_location );
                                }
                        }
                }
                glEnd();
        }
	glDisable( GL_TEXTURE_2D );
        glEndList ();
}

void Model::draw()
{
#ifdef VR_JUGGLER
        glCallList (*list_num);
#else
        glCallList (list_num);
#endif
}

void Model::draw_mesh()
{
        glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
#ifdef VR_JUGGLER
	glCallList (*list_num);
#else
	glCallList (list_num);
#endif
        glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
}

void Model::reloadTextures()
{
        for (int i = 0; i < m_numMaterials; i++)
	{
                if (m_pMaterials[i].texture.image_data)
		{
#ifdef VR_JUGGLER
			*m_pMaterials[i].m_texture = LoadGLTexture (
				m_pMaterials[i].texture.image_data,
				m_pMaterials[i].texture.width,
				m_pMaterials[i].texture.height);
#else
			m_pMaterials[i].m_texture = LoadGLTexture (
				m_pMaterials[i].texture.image_data,
				m_pMaterials[i].texture.width,
				m_pMaterials[i].texture.height);
#endif
		}
		else
		{
#ifdef VR_JUGGLER
			*m_pMaterials[i].m_texture = 0;
#else
			m_pMaterials[i].m_texture = 0;
#endif
		}
	}
}

// loads a PPM image (P6 format)
void Model::load_ppm_p6 (char *fname, unsigned int *w, unsigned int *h,
                         unsigned char **data, int mallocflag)
{
	printf("LOADING MODEL PPM P6\n");
    
        FILE *fp;
        char P, num;
        int max;
        char s[1000];

        if (! (fp = fopen (fname, "rb")))
        {
                fprintf (stderr, "%s: cant open image file: %s", progname,
			 fname);
                //exit (0);
        }

        fscanf (fp, "%c%c\n", &P, &num);
        if ((P != 'P') || (num != '6'))
        {
                fprintf (stderr, "%s: Unknown file format for image: %c%c\n",
			 progname, P, num);
                //exit (0);
        }

        do
        {
                fgets (s, 999, fp);
        }
        while (s[0] == '#');

        sscanf (s, "%d%d", w, h);
        fgets (s, 999, fp);
        sscanf (s, "%d", &max);

        if (mallocflag)
                if (! (*data = (unsigned char *)malloc (*w * *h * 3)))
                {
                        fprintf (stderr,
				 "%s: Can't allocate memory for image data\n",
				 progname);
                        //exit (0);
                }

        fread (*data, 3, *w * *h, fp);
        fclose (fp);
}

// loads a PPM image (P3 format)
void Model::load_ppm_p3 (char *fname, unsigned int *w, unsigned int *h,
                         unsigned char **data, int mallocflag)
{
	printf("LOADING MODEL PPM P3\n");
        FILE *fp;
        int max_color_val = 0;
        char P, num;
        char dummy_text[1000];
        unsigned long counter = 0;
        unsigned int val;

        // open file
        if (!(fp = fopen (fname, "r")))
        {
                fprintf (stderr, "%s: Can't open file '%s'\n", progname, fname);
                //exit (0);
        }

        // get type of PPM image.
        fscanf(fp, "%c%c\n", &P, &num);
        if ((P != 'P') || (num != '3'))
        {
                fprintf (stderr,
			 "%s: Bad PPM format, should be P3, but is %c%c.\n",
			 progname, P, num);
                //exit (0);
        }

        // discard comments in ppm
        do
        {
                fgets(dummy_text, 999, fp);
        }
        while (dummy_text[0] == '#' ||
               (dummy_text[0] == '/' &&
                (dummy_text[1] == '/' || dummy_text[1] == '*')
                )
               );


        // get width and height of ppm image
        sscanf(dummy_text, "%d%d", w, h);

        // get max color range, program doesn't do anything with this currently.
        fgets(dummy_text, 999, fp);
        sscanf(dummy_text, "%d", &max_color_val);

        if (mallocflag)
        {
                // allocate space for texture
                data[0] = new unsigned char[*w * *h * 3];
        }

        // read in texture data
        while(!feof (fp) && counter < (*w * *h * 3))
        {
                // stored as contiguous sets of rgb values
                fscanf (fp, "%u", &val); // read in a color value
                if (!feof (fp))
                {
                        data[0][counter] = (char) val; // store in data array
                        counter++;
                }
        }

        fclose(fp);
        return;
}

// Load Bitmaps And Convert To Textures
GLuint Model::LoadGLTexture (const unsigned char *image_data_,
			     unsigned int tex_width_, unsigned int tex_height_)
{
#ifdef VR_JUGGLER
	static vrj::GlContextData<GLuint> texture;
        glGenTextures(1, &(*texture));
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glBindTexture(GL_TEXTURE_2D, *texture);
#else
	static GLuint texture;
        glGenTextures(1, &texture);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glBindTexture(GL_TEXTURE_2D, texture);
#endif

        gluBuild2DMipmaps (GL_TEXTURE_2D, 3, tex_width_, tex_height_,
                           GL_RGB, GL_UNSIGNED_BYTE,
                           image_data_);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexEnvf(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

#ifdef VR_JUGGLER
	return *texture; // Return The Status
#else
	return texture; // Return The Status
#endif
}
