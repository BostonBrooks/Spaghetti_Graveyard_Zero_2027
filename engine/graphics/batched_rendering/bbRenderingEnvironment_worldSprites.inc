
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

    GLuint program = createWorldProgram();
    rendering_environment->world_program = program;
    //rendering_environment->layer_location = glGetUniformLocation(rendering_environment->widget_program, "layer");

    glCreateVertexArrays(1, &rendering_environment->world_vao);
    glCreateBuffers(1, &rendering_environment->world_vbo);


    ///May want to allocate this dynamically
    glNamedBufferStorage(
        rendering_environment->world_vbo,
        200000 * sizeof(bbWorldSpriteVertex),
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
        rendering_environment->world_vao, 0, 3,
        GL_FLOAT, GL_FALSE, offsetof(bbWorldSpriteVertex, i));

    glVertexArrayAttribBinding(rendering_environment->world_vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->world_vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->world_vao, 1, 4,
        GL_FLOAT, GL_FALSE,
        offsetof(bbWorldSpriteVertex, u0));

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

    // Advance buffer binding 0 once per sprite instance
    glVertexArrayBindingDivisor(
        rendering_environment->world_vao, 0, 1);

    //Get uniform locations and init


    rendering_environment->buffer_size_id =
        glGetUniformLocation(program, "buffer_size");
    glProgramUniform2f(program, rendering_environment->buffer_size_id, 720.f, 480.f);

    rendering_environment->scale_id =
        glGetUniformLocation(program, "scale");
    glProgramUniform1f(program, rendering_environment->scale_id, 1.f);

    rendering_environment->camera_sub_square_id =
        glGetUniformLocation(program, "camera_sub_square");
    glProgramUniform3f(program, rendering_environment->camera_sub_square_id, 0.f, 0.f, 0.f);

    rendering_environment->delta_square_id =
    glGetUniformLocation(program, "delta_square");
    glProgramUniform2i(program, rendering_environment->delta_square_id, 0, 0);

    return bbSuccess;
}
