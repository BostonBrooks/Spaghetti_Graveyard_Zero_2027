#define GL_GLEXT_PROTOTYPES
#include <GL/gl.h>
#include <GL/glext.h>

#ifdef BB_CSFML3
#include <CSFML/System.h>
#include <CSFML/Graphics.h>
#include <CSFML/Window.h>
#include <CSFML/Network.h>

#define sfTrue true
#define sfFalse false
#define sfBool bool
#endif

#ifndef BB_CSFML3
#include <SFML/OpenGL.h>
#include <SFML/System.h>
#include <SFML/Graphics.h>
#include <SFML/Window.h>
#include <SFML/Network.h>
#endif


