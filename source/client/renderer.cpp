#include "renderer.h"

#include <glad/glad.h>

#include <filesystem>
#include <fstream>
#include <iterator>

RenderBuffer::RenderBuffer(uint32_t size)
    : mappedSize(size)
{
    glCreateBuffers(1, &handle);

    GLbitfield storageFlags = GL_MAP_WRITE_BIT | GL_MAP_READ_BIT | GL_MAP_PERSISTENT_BIT | GL_MAP_COHERENT_BIT;
    glNamedBufferStorage(handle, size, nullptr, storageFlags);
    mappedRegion = glMapNamedBufferRange(handle, 0, size, storageFlags);
}

RenderBuffer::~RenderBuffer()
{
    glUnmapNamedBuffer(handle);
    glDeleteBuffers(1, &handle);
}

void RenderBuffer::Upload(const void* data, uint32_t size, uint32_t offset)
{
    uint8_t* dest = reinterpret_cast<uint8_t*>(mappedRegion) + offset;
    std::memcpy(dest, data, size);
}

RenderPipeline& RenderPipeline::SetProgram(std::string_view name)
{
    std::string nameStr = std::string(name);
    programName = nameStr;

    if (programMap.contains(nameStr))
        programHandle = programMap.at(nameStr);

    [[maybe_unused]] auto checkShaderStatus = [](GLuint handle)
    {
		char info[512];
		GLint success;
		glGetShaderiv(handle, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			glGetShaderInfoLog(handle, 512, nullptr, info);
            SDL_Log("Failed to compile shader: %s\n", info);
		}
    };

    auto compileShader = [&](const std::string& shaderName, GLenum type)
    {
        auto shaderDir = std::filesystem::path(ASSET_DIR) / "shaders";

        std::ifstream file;
        file.open(shaderDir / shaderName);
        const auto source = std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
        const char* s = source.c_str(); // why is this necessary
        GLuint shader = glCreateShader(type);
        glShaderSource(shader, 1, &s, nullptr);
        glCompileShader(shader);
        checkShaderStatus(shader);
        return shader;
    };

    GLuint vertexShader = compileShader(nameStr + ".vert", GL_VERTEX_SHADER);
    GLuint fragmentShader = compileShader(nameStr + ".frag", GL_FRAGMENT_SHADER);

    programHandle = glCreateProgram();

    glAttachShader(programHandle, vertexShader);
    glAttachShader(programHandle, fragmentShader);
    glLinkProgram(programHandle);

    GLint success;
    char info[512];
    glGetProgramiv(programHandle, GL_LINK_STATUS, &success);
    if (!success) {
        glGetProgramInfoLog(programHandle, 512, NULL, info);
        SDL_Log("Failed to link shader program: %s\n", info);
    }

    glDeleteShader(vertexShader);
    glDeleteShader(fragmentShader);

    return *this;
}

RenderPass& RenderPass::BindPipeline(const RenderPipeline* pipeline)
{
    commandList.emplace_back(Cmd::BindPipeline{pipeline});
    return *this;
}

RenderPass& RenderPass::BindVertexBuffer(const RenderBuffer* buffer)
{ 
    commandList.emplace_back(Cmd::BindVertexBuffer{buffer});
    return *this; 
}

RenderPass& RenderPass::Clear()
{
    commandList.emplace_back(Cmd::Clear{});
    return *this;
}

RenderPass& RenderPass::Draw(uint32_t count, uint32_t instanceCount, uint32_t firstVertex, uint32_t firstInstance)
{
    commandList.emplace_back(Cmd::Draw{count, instanceCount, firstVertex, firstInstance});
    return *this;
}

RenderPass& RenderPass::SetClearColor(const glm::vec4& color)
{
    commandList.emplace_back(Cmd::SetClearColor{color});
    return *this;
}

Renderer::Renderer(SDL_Window* window)
    : window(window)
{
    glContext = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, glContext);

    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress));
    SDL_Log("Running OpenGL %d.%d\n", GLVersion.major, GLVersion.minor);

    // this is necessary to make OpenGL behave even though we're not going to use it
    GLuint emptyVao;
    glCreateVertexArrays(1, &emptyVao);
    glBindVertexArray(emptyVao);
}

Renderer::~Renderer()
{
    SDL_GL_DestroyContext(glContext);
}

// maybe this can go somewhere else if we use std::variant elsewhere
// what this does is squish all the operator() of the different cases into one
// struct to use in std::variant
template<class... Ts> struct Overloaded : Ts... { using Ts::operator()...; };

// it's probably easier to use vulkan at this point
void Renderer::Submit(const RenderPass& pass)
{
    GLuint currentProgram = 0;
    for (const auto& cmd : pass.commandList)
    {
        std::visit(Overloaded{
            [](const Cmd::BindVertexBuffer& buffer)
            {
                glBindBufferBase(GL_SHADER_STORAGE_BUFFER, VERTEX_BUFFER_LOCATION, buffer.buffer->handle);
            },
            [&](const Cmd::BindPipeline& pipeline)
            {
                currentProgram = pipeline.pipeline->programHandle;
                glUseProgram(currentProgram);
            },
            [](const Cmd::Clear&)
            {
                glClear(GL_COLOR_BUFFER_BIT);
            },
            [&](const Cmd::PushConstant& constant)
            {
                std::visit(Overloaded{
                    [&](const float f)
                    {
                        if (currentProgram != 0)
                            glProgramUniform1f(currentProgram, constant.location, f);
                    },
                    [&](const uint32_t u)
                    {
                        if (currentProgram != 0)
                            glProgramUniform1ui(currentProgram, constant.location, u);
                    }
                }, constant.constant); 
            },
            [](const Cmd::Draw& draw)
            {
                glDrawArraysInstancedBaseInstance(GL_TRIANGLES, draw.firstVertex, draw.count, draw.instanceCount, draw.firstInstance);
            },
            [](const Cmd::SetClearColor& color)
            {
                glClearColor(color.color.r, color.color.g, color.color.b, color.color.a);
            }
        }, cmd);
    }
}


RenderBuffer& Renderer::UnitQuad() const
{
    // packed vertices and uvs, reconstruct in shader
    float quadVertices[] = {
         // vec3              // vec2
        -0.5f, -0.5f,  1.0f,  0.0f,  0.0f,
         0.5f, -0.5f,  1.0f,  1.0f,  0.0f,
        -0.5f,  0.5f,  1.0f,  0.0f,  1.0f,

        -0.5f,  0.5f,  1.0f,  0.0f,  1.0f,
         0.5f, -0.5f,  1.0f,  1.0f,  0.0f,
         0.5f,  0.5f,  1.0f,  1.0f,  1.0f
    };
    static RenderBuffer unitQuad = [=]()
    {
        auto buffer = RenderBuffer(sizeof(quadVertices));
        buffer.Upload(quadVertices, sizeof(quadVertices), 0);
        return buffer;
    }();

    return unitQuad;
}

std::string Renderer::ToString() const
{
    return "Renderer";
}
