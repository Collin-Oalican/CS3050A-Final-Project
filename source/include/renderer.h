#ifndef RENDERER_H
#define RENDERER_H

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>

#include <string>
#include <unordered_map>
#include <variant>
#include <vector>

struct RenderBuffer
{
    RenderBuffer(uint32_t size);
    ~RenderBuffer();

    void Upload(const void* data, size_t size, uint32_t offset);

    void SetFence();
    void WaitFence();
    
    GLuint handle;
    uint32_t mappedSize;
    void* mappedRegion;
    GLsync fence;
};

struct RenderPipeline
{
    RenderPipeline& SetColorBlending(bool enabled, GLenum srcFactor, GLenum dstFactor);

    // Sets the shader program of the current render pass:
    // argument should be the file name corresponding to the shaders excluding the
    // file extension. [name].vert and [name].frag
    RenderPipeline& SetProgram(std::string_view name);

    // probably don't need much else here, can assume we are always
    // rendering triangles
    
    struct BlendingState
    {
        bool enabled;
        GLenum srcFactor;
        GLenum dstFactor;
    } blending;

    std::string programName;
    GLuint programHandle;

private:
    static inline std::unordered_map<std::string, GLuint> programMap;
};

// Can add more types to this for use as uniforms in shaders
using ProgramConstantType = std::variant<float, uint32_t, glm::mat4>;

namespace Cmd
{
    struct BindPipeline 
    {
        const RenderPipeline* pipeline; 
    };

    struct BindStorageBuffer
    {
        uint32_t location;
        const RenderBuffer* buffer;
    };

    struct BindTexture
    {
        uint32_t location;
        uint32_t handle;
    };

    struct BindVertexBuffer
    { 
        const RenderBuffer* buffer;
    };

    struct Clear {};

    struct Draw
    {
        uint32_t count; 
        size_t instanceCount; 
        uint32_t firstVertex; 
        uint32_t firstInstance; 
    };

    struct DrawIndexed
    {
        uint32_t indexCount;
        uint32_t instanceCount;
        uint32_t firstIndex;
        int32_t vertexOffset;
        uint32_t firstInstance;
    };

    struct PushConstant
    {
        uint32_t location;
        ProgramConstantType constant;
    };

    struct SetClearColor
    {
        glm::vec4 color;
    };
}

using RenderCmd = std::variant<
    Cmd::BindPipeline,
    Cmd::BindStorageBuffer,
    Cmd::BindTexture,
    Cmd::BindVertexBuffer,
    Cmd::Clear,
    Cmd::PushConstant,
    Cmd::Draw,
    Cmd::DrawIndexed,
    Cmd::SetClearColor
>;

struct RenderPass
{
    RenderPass();
    ~RenderPass() = default;
    RenderPass& BindPipeline(const RenderPipeline* pipeline);
    RenderPass& BindStorageBuffer(uint32_t location, const RenderBuffer* buffer);
    RenderPass& BindTexture(uint32_t location, uint32_t handle);
    RenderPass& BindVertexBuffer(const RenderBuffer* buffer);
    RenderPass& Clear();
    RenderPass& Draw(uint32_t count, size_t instanceCount, uint32_t firstVertex, uint32_t firstInstance);
    RenderPass& DrawIndexed(uint32_t indexCount, uint32_t instanceCount, uint32_t firstIndex, int32_t vertexOffset, uint32_t firstInstance);
    RenderPass& PushConstant(uint32_t location, ProgramConstantType constant);
    RenderPass& SetClearColor(const glm::vec4& color);

    std::vector<RenderCmd> commandList;
};

class Renderer
{
public:
    Renderer(SDL_Window* window);
    ~Renderer();
    Renderer(const Renderer &) = delete;
    Renderer& operator=(const Renderer &) = delete;

    void BeginFrame();
    void EndFrame();

    void Submit(const RenderPass& pass);

    void UpdateViewport();

    RenderBuffer& UnitQuad() const;
    glm::mat4 Projection() const;

    glm::ivec2 VirtualSize() const;
    float LogicalScale() const;
    float PixelScale() const;
    glm::vec2 WindowToVirtual(float x, float y) const;

    TTF_Font* GetFont(float size);

    std::string ToString() const;

    SDL_Window* window;
private:
    friend class TextBox;
    SDL_GLContext glContext;
    TTF_TextEngine* textEngine;
    std::unordered_map<float, TTF_Font*> fontCache;
    GLuint vao;

    // The vertex buffer will always be in this location in shaders
    static constexpr int VERTEX_BUFFER_LOCATION = 0;

    glm::mat4 projection;
    glm::ivec2 virtualSize{ 640, 480 };
    // SDL differentiates between "logical" and real pixels to account for weird OS level scaling
    float logicalScale = 1.0f; // use this for input and gui purposes
    float pixelScale = 1.0f; // use only for rendering
};

#endif // RENDERER_H
