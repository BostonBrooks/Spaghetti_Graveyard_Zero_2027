

GLuint createWidgetProgram(void) {
    GLuint vertex = bbShader_compileFromFile(
    GL_VERTEX_SHADER,
    "batched_rendering/widget_sprite.vert");
    GLuint fragment = bbShader_compileFromFile(
        GL_FRAGMENT_SHADER,
        "batched_rendering/widget_sprite.frag");
    GLuint program = bbShader_linkProgram(vertex, fragment);
    glDeleteShader(vertex);
    glDeleteShader(fragment);

    return program;
}

bbFlag bbRenderingEnvironment_initWidget(bbGraphics_app* graphics_app, bbRenderingEnvironment *rendering_environment) {

    // Create pixel buffer drawing program


    sfContext_setActive(graphics_app->default_context, sfTrue);

    rendering_environment->widget_program = createWidgetProgram();
    //rendering_environment->layer_location = glGetUniformLocation(rendering_environment->widget_program, "layer");

    glCreateVertexArrays(1, &rendering_environment->widget_vao);
    glCreateBuffers(1, &rendering_environment->widget_vbo);


    //May want to allocate this dynamically
    glNamedBufferStorage(
        rendering_environment->widget_vbo,
        200000 * sizeof(bbWidgetSpriteVertexBuffer_element),
        NULL,
        GL_DYNAMIC_STORAGE_BIT
    );

    glVertexArrayVertexBuffer(
        rendering_environment->widget_vao,
        0, // Binding index
        rendering_environment->widget_vbo,
        0, // Offset
        sizeof(bbWidgetSpriteVertex) // Stride
    );



    // Position
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 0);

    glVertexArrayAttribFormat(
        rendering_environment->widget_vao, 0, 2,
        GL_FLOAT, GL_FALSE, offsetof(bbWidgetSpriteVertex, x));

    glVertexArrayAttribBinding(rendering_environment->widget_vao, 0, 0);

    // Texture coordinates
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 1);

    glVertexArrayAttribFormat(
        rendering_environment->widget_vao, 1, 2,
        GL_FLOAT, GL_FALSE,
        offsetof(bbWidgetSpriteVertex, u));

    glVertexArrayAttribBinding(rendering_environment->widget_vao, 1, 0);


    // Layer
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 2);

    glVertexArrayAttribIFormat(
        rendering_environment->widget_vao,
        2, 1, GL_UNSIGNED_INT,
        offsetof(bbWidgetSpriteVertex, layer));

    glVertexArrayAttribBinding(
        rendering_environment->widget_vao, 2, 0);


    // Binding
    glEnableVertexArrayAttrib(rendering_environment->widget_vao, 3);

    glVertexArrayAttribIFormat(
        rendering_environment->widget_vao,
        3, 1, GL_UNSIGNED_INT,
        offsetof(bbWidgetSpriteVertex, binding));

    glVertexArrayAttribBinding(
        rendering_environment->widget_vao, 3, 0);



    return bbSuccess;
}
