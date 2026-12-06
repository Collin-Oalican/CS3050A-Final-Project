#ifndef WIDGET_H
#define WIDGET_H

#include "tile.h"

#include <glm/fwd.hpp>
#include <glm/glm.hpp>
#include <SDL3/SDL.h>

#include <cstddef>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>
#include <vector>
#include <utility>

// This mixin is used to prevent Widgets from being created without being a unique_ptr,
// see how it is used in client.cpp for an example on how this works.
// Make sure to friend this in Widget subclasses
template <typename Derived>
class WidgetCreate
{
public:
    template <typename... Args>
    static auto Create(Args&&... args)
    {
        auto widget = std::shared_ptr<Derived>(new Derived(std::forward<Args>(args)...));
        widget->PostCreate();
        return widget;
    }
};

class Widget : public std::enable_shared_from_this<Widget>
{
public:
    enum class LayoutOrigin
    {
        TOP_LEFT, TOP_CENTER, TOP_RIGHT,
        MIDDLE_LEFT, CENTER, MIDDLE_RIGHT,
        BOTTOM_LEFT, BOTTOM_CENTER, BOTTOM_RIGHT
    };

    using Callback = std::function<void(Widget&)>;
    using UpdateCallback = std::function<void(Widget&, float)>;

    // Not all widgets will implement every parameter, the first four are required
    struct CreateInfo
    {
        std::string name = "unnamed-widget"; // internal name for the widget
        LayoutOrigin anchor;                 // attachment point on the parent widget
        LayoutOrigin pivot;                  // attachment point on this widget to the anchor
        glm::ivec2 position;                 // position relative to anchor
        glm::ivec2 size;                     // bounding box size in pixels
        glm::vec4 bgColor{};                 // 
        float cornerRounding = 0.0f;         //
        Callback hoverEnteredCb = nullptr;
        Callback hoverExitedCb = nullptr;
        Callback focusGainedCb = nullptr;
        Callback focusLostCb = nullptr;
        UpdateCallback updateCb = nullptr;
        float rotation = 0.0f; // radians ccw
    };

    enum class Type : uint32_t // this must be 4 bytes
    {
        QUAD,
        HEX,
        TEXT, // text requires special handling
        HEX_GRID
    };

    // MAKE SURE THIS FOLLOWS STD430 ALIGNMENT!!!!
    // Put all the instance params that widgets need in here
    // (some might not use all of them)
    struct alignas(16) RenderInstanceParams
    {
        glm::ivec2 position;
        glm::ivec2 size;
        glm::vec4 color;
        float cornerRounding;
        Type widgetType;
        alignas(16) glm::mat4 rotation = glm::mat4(1.0);

        // only applicable to hex widgets
        uint32_t hexNumber = 1;
        Tile::Biome hexBiome = Tile::Biome::DESERT;
    };

    static_assert(offsetof(RenderInstanceParams, rotation) % alignof(RenderInstanceParams) == 0);

    virtual ~Widget() = default;

    virtual void PostCreate() {}

    virtual void OnViewportChanged() {}

    virtual void AddChild(const std::shared_ptr<Widget>& child);
    void RemoveChild(const std::shared_ptr<Widget>& child);

    // returns true if the event was handled, false if not
    virtual bool HandleEvent(const SDL_Event& event) = 0;

    // Each widget will return a struct of it's render params
    // to be instanced
    virtual RenderInstanceParams RenderParams() = 0;

    virtual void Update(float dt);

    virtual glm::ivec2 GetAbsolutePosition() const final;

    void SetSize(const glm::ivec2& newSize);

    // is a point inside this widget, should be implemented depending on it's shape
    virtual bool IsInside(const glm::ivec2& pos) const = 0;

    virtual void HoverEntered() final;
    virtual void HoverExited() final;

    virtual void FocusedGained();
    virtual void FocusLost();

    std::weak_ptr<Widget> parent;
    std::vector<std::shared_ptr<Widget>> children;

    std::string name;
    bool hovered = false;
    bool focused = false;
    bool visible = true;

protected:
    LayoutOrigin anchor;
    LayoutOrigin pivot;
    glm::ivec2 position;
    glm::ivec2 size;
    float rotation; // radians ccw

    Callback hoverEnteredCb = nullptr;
    Callback hoverExitedCb = nullptr;
    Callback focusGainedCb = nullptr;
    Callback focusLostCb = nullptr;
    UpdateCallback updateCb = nullptr;

    Widget(const CreateInfo& info);
};

#endif // WIDGET_H
