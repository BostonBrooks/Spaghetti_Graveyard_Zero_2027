


GLuint createPixelBufferProgram(void) {
    GLuint vertex = bbShader_compileFromFile(
        GL_VERTEX_SHADER, "batched_rendering/pixel_buffer.vert");

    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER, "batched_rendering/pixel_buffer.frag");


    GLuint pixel_buffer_program;
    pixel_buffer_program = glCreateProgram();

    glAttachShader(pixel_buffer_program, vertex);
    glAttachShader(pixel_buffer_program, fragment);

    glLinkProgram(pixel_buffer_program);

    GLint success;
    glGetProgramiv(pixel_buffer_program, GL_LINK_STATUS, &success);

    if (!success) {
        char log[4096];

        glGetProgramInfoLog(pixel_buffer_program, sizeof(log), NULL, log);

        bbDebug( "Program linking failed:\n%s\n", log);
        exit(EXIT_FAILURE);
    }

    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return pixel_buffer_program;
}


bbFlag bbRenderingEnvironment_initPixelBuffer(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment) {

    // Create pixel buffer drawing program


    sfContext_setActive(graphics_app->default_context, sfTrue);
    rendering_environment->pixel_buffer_program = createPixelBufferProgram();

    glCreateVertexArrays(1, &rendering_environment->pixelbuffer_vao);
    glCreateBuffers(1, &rendering_environment->pixelbuffer_vbo);


    glNamedBufferStorage(
        rendering_environment->pixelbuffer_vbo,
        24 * sizeof(GLfloat),
        NULL,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(
        rendering_environment->pixelbuffer_vao,
        0, // Binding index
        rendering_environment->pixelbuffer_vbo,
        0, // Offset
        4 * sizeof(GLfloat) // Stride
    );

    // Position
    glEnableVertexArrayAttrib(rendering_environment->pixelbuffer_vao, 0);

    glVertexArrayAttribFormat(
        rendering_environment->pixelbuffer_vao, 0, 2,
        GL_FLOAT, GL_FALSE, 0);

    glVertexArrayAttribBinding(rendering_environment->pixelbuffer_vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->pixelbuffer_vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->pixelbuffer_vao, 1, 2,
        GL_FLOAT, GL_FALSE,
        2 * sizeof(GLfloat));

    glVertexArrayAttribBinding(rendering_environment->pixelbuffer_vao, 1, 0);


    return bbSuccess;
}

