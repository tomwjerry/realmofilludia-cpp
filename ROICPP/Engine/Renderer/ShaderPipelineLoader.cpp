#include "ShaderPipelineLoader.h"
using namespace ROIEngine;

bool ShaderPipelineLoader::LoadShader(
	SDL_GPUDevice* device,
	std::string_view shaderFilename,
	Uint32 samplerCount,
	Uint32 uniformBufferCount,
	Uint32 storageBufferCount,
	Uint32 storageTextureCount,
	SDL_GPUShaderCreateInfo& shaderInfo,
	SDL_GPUShader* shader
)
{
	// Auto-detect the shader stage from the file name for convenience
	SDL_GPUShaderStage stage;
	if (shaderFilename.find(".vert") != std::string_view::npos)
	{
		stage = SDL_GPU_SHADERSTAGE_VERTEX;
	}
	else if (shaderFilename.find(".frag") != std::string_view::npos)
	{
		stage = SDL_GPU_SHADERSTAGE_FRAGMENT;
	}
	else
	{
		SDL_Log("Invalid shader stage!");
		return false;
	}

	std::string_view fullPath;
	SDL_GPUShaderFormat backendFormats = SDL_GetGPUShaderFormats(device);
	SDL_GPUShaderFormat format = SDL_GPU_SHADERFORMAT_INVALID;
	std::string_view entrypoint;

	if (backendFormats & SDL_GPU_SHADERFORMAT_SPIRV)
	{
		fullPath = "Shaders/Compiled/SPIRV/" + std::string(shaderFilename) + ".spv";
		format = SDL_GPU_SHADERFORMAT_SPIRV;
		entrypoint = "main";
	}
	else if (backendFormats & SDL_GPU_SHADERFORMAT_MSL)
	{
		fullPath = "Shaders/Compiled/MSL/" + std::string(shaderFilename) + ".msl";
		format = SDL_GPU_SHADERFORMAT_MSL;
		entrypoint = "main0";
	}
	else if (backendFormats & SDL_GPU_SHADERFORMAT_DXIL)
	{
		fullPath = "Shaders/Compiled/DXIL/" + std::string(shaderFilename) + ".dxil";
		format = SDL_GPU_SHADERFORMAT_DXIL;
		entrypoint = "main";
	}
	else {
		SDL_Log("%s", "Unrecognized backend shader format!");
		return false;
	}

	std::string code;
	this->fileSystem->ReadFile(ROIEngine::Folder{ "", "", false}, fullPath, code);
	if (code.empty())
	{
		SDL_Log("Failed to load shader from disk! %s", fullPath);
		return false;
	}

	shaderInfo = {
		code.size(),
		(const Uint8*)code.data(),
		entrypoint.data(),
		format,
		stage,
		samplerCount,
		uniformBufferCount,
		storageBufferCount,
		storageTextureCount
	};
	shader = SDL_CreateGPUShader(device, &shaderInfo);
	if (shader == NULL)
	{
		SDL_Log("Failed to create shader!");
		return false;
	}

	return true;
}

bool ShaderPipelineLoader::CreateComputePipelineFromShader(
	SDL_GPUDevice* device,
	SDL_GPUShaderCreateInfo shaderInfo,
	SDL_GPUComputePipelineCreateInfo createInfo,
	SDL_GPUComputePipeline* pipeline
)
{
	SDL_GPUShaderFormat backendFormats = SDL_GetGPUShaderFormats(device);
	SDL_GPUShaderFormat format = SDL_GPU_SHADERFORMAT_INVALID;

	// Make a copy of the create data, then overwrite the parts we need
	SDL_GPUComputePipelineCreateInfo newCreateInfo = createInfo;
	newCreateInfo.code = shaderInfo.code;
	newCreateInfo.code_size = shaderInfo.code_size;
	newCreateInfo.entrypoint = shaderInfo.entrypoint;
	newCreateInfo.format = shaderInfo.format;

	pipeline = SDL_CreateGPUComputePipeline(device, &newCreateInfo);
	if (pipeline == NULL)
	{
		SDL_Log("Failed to create compute pipeline!");
		return false;
	}

	return pipeline;
}