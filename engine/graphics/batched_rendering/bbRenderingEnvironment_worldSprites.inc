
GLuint createWorldProgram(void) {

    GLuint vertex = bbShader_compileFromFile(
    GL_VERTEX_SHADER,
    "batched_rendering/world_sprite.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "batched_rendering/world_sprite.frag");
    GLuint program = bbShader_linkProgram(vertex, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

bbFlag bbRenderingEnvironment_initWorld(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment) {

    // Create pixel buffer drawing program


    sfContext_setActive(graphics_app->default_context, sfTrue);

    rendering_environment->world_program = createWorldProgram();
    //rendering_environment->layer_location = glGetUniformLocation(rendering_environment->widget_program, "layer");

    glCreateVertexArrays(1, &rendering_environment->world_vao);
    glCreateBuffers(1, &rendering_environment->world_vbo);


    ///May want to allocate this dynamically
    glNamedBufferStorage(
        rendering_environment->world_vbo,
        200000 * sizeof(bbWorldSpriteVertexBuffer_element),
        NULL,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(
        rendering_environment->world_vao,
        0, // Binding index
        rendering_environment->world_vbo,
        0, // Offset
        sizeof(bbWorldSpriteVertex) // Stride
    );



    // Position
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 0);

    glVertexArrayAttribFormat(
        rendering_environment->world_vao, 0, 2,
        GL_FLOAT, GL_FALSE, offsetof(bbWorldSpriteVertex, x));

    glVertexArrayAttribBinding(rendering_environment->world_vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->world_vao, 1, 2,
        GL_FLOAT, GL_FALSE,
        offsetof(bbWorldSpriteVertex, u));

    glVertexArrayAttribBinding(rendering_environment->world_vao, 1, 0);


    // Layer
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 2);

    glVertexArrayAttribIFormat(
        rendering_environment->world_vao,
        2, 1, GL_UNSIGNED_INT,
        offsetof(bbWorldSpriteVertex, layer));

    glVertexArrayAttribBinding(
        rendering_environment->world_vao, 2, 0);


    // Binding
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 3);

    glVertexArrayAttribIFormat(
        rendering_environment->world_vao,
        3, 1, GL_UNSIGNED_INT,
        offsetof(bbWorldSpriteVertex, binding));

    glVertexArrayAttribBinding(
        rendering_environment->world_vao, 3, 0);

    return bbSuccess;
}
