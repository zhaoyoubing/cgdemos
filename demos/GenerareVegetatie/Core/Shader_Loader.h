/* Alexandru-Catalin Ciobanu 341C4*/
#pragma once

#include "GL/glew.h"
#include "GL/freeglut.h"
#include <iostream>

	class Shader_Loader{
	private:

		std::string ReadShader(const char *filename);
		GLuint CreateShader(GLenum shaderType,
			std::string source,
			const char* shaderName);

	public:

		Shader_Loader(void);
		~Shader_Loader(void);

		GLuint CreateProgram(const char* VertexShaderFilename,
			const char* FragmentShaderFilename);

		GLuint CreateProgram(const char* VertexShaderFilename, 
							const char* GeometryShaderFilename,
							const char* FragmentShaderFilename);

		GLuint CreateProgram(const char* VertexShaderFilename,
			const char* TesselationControlShaderFilename,
			const char* TesselationEvaluationShaderFilename,
			const char* FragmentShaderFilename);

		GLuint CreateProgram(const char* VertexShaderFilename,
			const char* TesselationControlShaderFilename,
			const char* TesselationEvaluationShaderFilename,
			const char* GeometryShaderFilename,
			const  char* FragmentShaderFilename);


	};

