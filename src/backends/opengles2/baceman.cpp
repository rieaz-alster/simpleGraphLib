void CGLES2Graph::InitVBO()
{
	// glGenBuffers(1, &m_vbo[m_currVboIt]);
	// glBindBuffer(GL_ARRAY_BUFFER, m_vbo[m_currVboIt]);
	CreateVBO();
	
	TEXTURE_ARRAY = glGetAttribLocation ( uiProgramObject , "inTexCoord");  // TEXTURE_ARRAY  = 1 = 1
	COLOR_ARRAY   = glGetAttribLocation ( uiProgramObject , "inColor");     // COLOR_ARRAY    = 0 = 2
	VERTEX_ARRAY  = glGetAttribLocation  ( uiProgramObject , "inVertex");   // VERTEX_ARRAY   = 2 = 0


#ifdef MODE3D
	glEnableVertexAttribArray(VERTEX_ARRAY);
	glVertexAttribPointer(VERTEX_ARRAY, 3, GL_FLOAT, GL_FALSE, VTX_COMPONENT_COUNT * sizeof(GL_FLOAT), 0);

	glEnableVertexAttribArray(TEXTURE_ARRAY);
	glVertexAttribPointer(TEXTURE_ARRAY, 2, GL_FLOAT, GL_FALSE, VTX_COMPONENT_COUNT * sizeof(GL_FLOAT), (void*)12);

	glEnableVertexAttribArray(COLOR_ARRAY);
	glVertexAttribPointer(COLOR_ARRAY, 4, GL_FLOAT, GL_FALSE, VTX_COMPONENT_COUNT * sizeof(GL_FLOAT), (void*)20);
#else
	glEnableVertexAttribArray(VERTEX_ARRAY);
	glVertexAttribPointer(VERTEX_ARRAY, 2, GL_FLOAT, GL_FALSE, VTX_COMPONENT_COUNT * sizeof(GL_FLOAT), 0);
	
	glEnableVertexAttribArray(TEXTURE_ARRAY);
	glVertexAttribPointer(TEXTURE_ARRAY, 2, GL_FLOAT, GL_FALSE, VTX_COMPONENT_COUNT * sizeof(GL_FLOAT), (void*)8);

	glEnableVertexAttribArray(COLOR_ARRAY);
	glVertexAttribPointer(COLOR_ARRAY, 4, GL_FLOAT, GL_FALSE, VTX_COMPONENT_COUNT * sizeof(GL_FLOAT), (void*)16);
#endif
}

void CGLES2Graph::InitShader(char* vtxContents, char* fragContents)
{
	SetVertexShader(vtxContents);
	SetFragmentShader(fragContents);
	CreateProgramObject();

	i32MatViewLocation = glGetUniformLocation(uiProgramObject, "myViewMatrix");
	i32MatProjLocation = glGetUniformLocation(uiProgramObject, "myProjMatrix");
	//ConvertMtxToMtxGLES2(m_matrixView, m_matViewES2);
	glUniformMatrix4fv(i32MatViewLocation, 1, GL_FALSE, &m_matrixView->m_mat[0][0]);
	glUniform1i(glGetUniformLocation(uiProgramObject, "sTexture"), 0);

	m_isFontUniform = glGetUniformLocation(uiProgramObject, "isFont");
}