#pragma once
#include "SDL3/SDL.h"
#include "../Application/Filesystem.h"

namespace ROIEngine
{
	class ShaderPipelineLoader
	{
	public:
		ShaderPipelineLoader(Filesystem* fileSystem) : fileSystem(fileSystem) {}
		bool LoadShader(
			SDL_GPUDevice* device,
			std::string_view shaderFilename,
			Uint32 samplerCount,
			Uint32 uniformBufferCount,
			Uint32 storageBufferCount,
			Uint32 storageTextureCount,
			SDL_GPUShaderCreateInfo& shaderInfo,
			SDL_GPUShader* shader
		);
		bool CreateComputePipelineFromShader(
			SDL_GPUDevice* device,
			SDL_GPUShaderCreateInfo shaderInfo,
			SDL_GPUComputePipelineCreateInfo createInfo,
			SDL_GPUComputePipeline* pipeline
		);
	private:
		Filesystem* fileSystem;
	};
}
