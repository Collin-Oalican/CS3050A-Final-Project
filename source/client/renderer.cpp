#include "renderer.h"

#include "textBox.h"

#include "SDL3_ttf/SDL_ttf.h"

#include <glad/glad.h>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>

#include <cmath>
#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <stdexcept>

// Hint to use dedicated GPU on windows
#ifdef _WIN32
#include <Windows.h>
extern "C"
{
    __declspec(dllexport) DWORD NvOptimusEnablement = 0x00000001;
    __declspec(dllexport) DWORD AmdPowerXpressRequestHighPerformance = 0x00000001;
}
#endif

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

void RenderBuffer::Upload(const void* data, size_t size, uint32_t offset)
{
    uint8_t* dest = reinterpret_cast<uint8_t*>(mappedRegion) + offset;
    std::memcpy(dest, data, size);
}

void RenderBuffer::SetFence()
{
    if (fence)
        glDeleteSync(fence);

    fence = glFenceSync(GL_SYNC_GPU_COMMANDS_COMPLETE, 0);
}

void RenderBuffer::WaitFence()
{
    if (!fence)
        return;

    glClientWaitSync(fence, GL_SYNC_FLUSH_COMMANDS_BIT, GL_TIMEOUT_IGNORED);
    glDeleteSync(fence);
    fence = nullptr;
}

RenderPipeline& RenderPipeline::SetColorBlending(bool enabled, GLenum srcFactor, GLenum dstFactor)
{
    blending = { enabled, srcFactor, dstFactor };
    return *this;
}

RenderPipeline& RenderPipeline::SetProgram(std::string_view name)
{
    std::string nameStr = std::string(name);
    programName = nameStr;

    if (programMap.contains(nameStr))
    {
        programHandle = programMap.at(nameStr);
        return *this;
    }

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

    programMap.emplace(nameStr, programHandle);

    return *this;
}

RenderPass::RenderPass()
{
    commandList.reserve(std::variant_size_v<RenderCmd>);
}

RenderPass& RenderPass::BindPipeline(const RenderPipeline* pipeline)
{
    commandList.emplace_back(Cmd::BindPipeline{ pipeline });
    return *this;
}

RenderPass& RenderPass::BindStorageBuffer(uint32_t location, const RenderBuffer* buffer)
{
    commandList.emplace_back(Cmd::BindStorageBuffer{ location, buffer });
    return *this;
}

RenderPass& RenderPass::BindTexture(uint32_t location, uint32_t handle)
{
    commandList.emplace_back(Cmd::BindTexture{ location, handle });
    return *this;
}

RenderPass& RenderPass::BindVertexBuffer(const RenderBuffer* buffer)
{ 
    commandList.emplace_back(Cmd::BindVertexBuffer{ buffer });
    return *this; 
}

RenderPass& RenderPass::Clear()
{
    commandList.emplace_back(Cmd::Clear{});
    return *this;
}

RenderPass& RenderPass::Draw(uint32_t count, size_t instanceCount, uint32_t firstVertex, uint32_t firstInstance)
{
    commandList.emplace_back(Cmd::Draw{ count, instanceCount, firstVertex, firstInstance });
    return *this;
}

RenderPass& RenderPass::DrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance)
{
    commandList.emplace_back(Cmd::DrawIndexed{ indexCount, instanceCount, firstIndex, vertexOffset, firstInstance });
    return *this;
}

RenderPass& RenderPass::PushConstant(uint32_t location, ProgramConstantType constant)
{
    commandList.emplace_back(Cmd::PushConstant{ location, constant });
    return *this;
}

RenderPass& RenderPass::SetClearColor(const glm::vec4& color)
{
    commandList.emplace_back(Cmd::SetClearColor{ color });
    return *this;
}

Renderer::Renderer(SDL_Window* window)
    : window(window)
{
    glContext = SDL_GL_CreateContext(window);
    SDL_GL_MakeCurrent(window, glContext);

    gladLoadGLLoader(reinterpret_cast<GLADloadproc>(SDL_GL_GetProcAddress));
    SDL_Log("Running OpenGL %d.%d\n", GLVersion.major, GLVersion.minor);

    const unsigned char* videoDevice = glGetString(GL_RENDERER);

    SDL_Log("SDL Video Driver: %s", SDL_GetCurrentVideoDriver());
    if (videoDevice) {
        SDL_Log("SDL Video Device: %s", videoDevice);
    }

    UpdateViewport();

    glCreateVertexArrays(1, &vao);
    glBindVertexArray(vao);

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    TTF_Init();
    textEngine = TTF_CreateGLTextEngine();

    auto* defaultFont = TTF_OpenFont((std::filesystem::path(ASSET_DIR) / "fonts" / "Roboto-Regular.ttf").string().c_str(), 24.0f);
    fontCache.emplace(24.0f, defaultFont);

    // this is not good
    TextBox::renderer = this;

    // enable vsync to avoid cooking your gpu
    if (!SDL_GL_SetSwapInterval(1))
        SDL_Log("Unable to enable vsync: %s", SDL_GetError());
}

Renderer::~Renderer()
{
    TTF_DestroyGLTextEngine(textEngine);
    SDL_GL_DestroyContext(glContext);
}

void Renderer::UpdateViewport()
{
    int logicalWidth = 0;
    int logicalHeight = 0;
    SDL_GetWindowSize(window, &logicalWidth, &logicalHeight);

    int pixelWidth = 0;
    int pixelHeight = 0;
    SDL_GetWindowSizeInPixels(window, &pixelWidth, &pixelHeight);

    if (logicalHeight <= 0 || pixelHeight <= 0)
        return;

    logicalScale = static_cast<float>(logicalHeight) / 480.0f;
    pixelScale = static_cast<float>(pixelHeight) / 480.0f;

    virtualSize = {
        static_cast<int>(std::lround(480.0f * static_cast<float>(logicalWidth) / static_cast<float>(logicalHeight))),
        480
    };

    projection = glm::ortho(0.0f, static_cast<float>(pixelWidth) / pixelScale, 480.0f, 0.0f, -1.0f, 1.0f);
}

void Renderer::BeginFrame()
{
    int width, height;
    SDL_GetWindowSizeInPixels(window, &width, &height);
    glViewport(0, 0, width, height);
    glClear(GL_COLOR_BUFFER_BIT);
}

void Renderer::EndFrame()
{
	SDL_GL_SwapWindow(window);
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
        std::visit(Overloaded {
            [&](const Cmd::BindPipeline& pipeline)
            {
                auto* p = pipeline.pipeline;
                if (p->blending.enabled)
                    glEnable(GL_BLEND);
                else
                    glDisable(GL_BLEND);

                glBlendFunc(p->blending.srcFactor, p->blending.dstFactor);

                currentProgram = p->programHandle;
                glUseProgram(currentProgram);
            },
            [&](const Cmd::BindStorageBuffer& buffer)
            {
                if (buffer.location == VERTEX_BUFFER_LOCATION)
                    throw std::runtime_error("Location 0 is reserved for the vertex buffer");
                glBindBufferBase(GL_SHADER_STORAGE_BUFFER, buffer.location, buffer.buffer->handle);
            },
            [&](const Cmd::BindTexture& tex)
            {
                glBindTextureUnit(tex.location, tex.handle);
            },
            [](const Cmd::BindVertexBuffer& buffer)
            {
                glBindBufferBase(GL_SHADER_STORAGE_BUFFER, VERTEX_BUFFER_LOCATION, buffer.buffer->handle);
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
                    },
                    [&](const glm::mat4& m)
                    {
                        if (currentProgram != 0)
                        	glProgramUniformMatrix4fv(currentProgram, constant.location, 1, GL_FALSE, glm::value_ptr(m));
                    }
                }, constant.constant); 
            },
            [](const Cmd::Draw& draw)
            {
                glDrawArraysInstancedBaseInstance(GL_TRIANGLES, draw.firstVertex, draw.count, static_cast<GLsizei>(draw.instanceCount), draw.firstInstance);
            },
            [](const Cmd::DrawIndexed& draw)
            {
                glDrawElementsInstancedBaseVertexBaseInstance(GL_TRIANGLES, draw.indexCount, GL_UNSIGNED_SHORT, 
                        (void*)(draw.firstIndex * sizeof(uint16_t)), draw.instanceCount, draw.vertexOffset, draw.firstInstance);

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

glm::mat4 Renderer::Projection() const
{
    return projection;
}

glm::ivec2 Renderer::VirtualSize() const
{
    return virtualSize;
}

float Renderer::LogicalScale() const
{
    return logicalScale;
}

float Renderer::PixelScale() const
{
    return pixelScale;
}

glm::vec2 Renderer::WindowToVirtual(float x, float y) const
{
    return { x / logicalScale, y / logicalScale };
}

TTF_Font* Renderer::GetFont(float size)
{
    if (fontCache.contains(size))
        return fontCache.at(size);

    auto* font = TTF_OpenFont((std::filesystem::path(ASSET_DIR) / "fonts" / "Roboto-Regular.ttf").string().c_str(), size);
    fontCache.emplace(size, font);

    return font;
}

std::string Renderer::ToString() const
{
    return "Renderer";
} 
