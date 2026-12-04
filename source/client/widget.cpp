#include "widget.h"

#include <algorithm>

Widget::Widget(const CreateInfo& info)
    : name(info.name), anchor(info.anchor), pivot(info.pivot), position(info.position), size(info.size), rotation(info.rotation),
    hoverEnteredCb(info.hoverEnteredCb), hoverExitedCb(info.hoverExitedCb),
    focusGainedCb(info.focusGainedCb), focusLostCb(info.focusLostCb), updateCb(info.updateCb)
{
}

void Widget::AddChild(const std::shared_ptr<Widget>& child)
{
    if (!child)
        return;

    children.push_back(child);
    child->parent = shared_from_this();
}

void Widget::RemoveChild(const std::shared_ptr<Widget>& child)
{
    if (!child)
        return;

    const auto it = std::ranges::find(children, child);
    if (it == children.end())
        return;

    (*it)->parent.reset();
    children.erase(it);
}

// this is terribly inefficient but it probably doesn't matter
// and I can't think of a better way - Collin O
glm::ivec2 Widget::GetAbsolutePosition() const
{
    auto layoutMultiplier = [](LayoutOrigin origin)
    {
        using enum LayoutOrigin;
        switch (origin)
        {
            case TOP_LEFT: return glm::vec2(0.0f, 0.0f);
            case TOP_CENTER: return glm::vec2(0.5f, 0.0f);
            case TOP_RIGHT: return glm::vec2(1.0f, 0.0f);

            case MIDDLE_LEFT: return glm::vec2(0.0f, 0.5f);
            case CENTER: return glm::vec2(0.5f, 0.5f);
            case MIDDLE_RIGHT: return glm::vec2(1.0f, 0.5f);

            case BOTTOM_LEFT: return glm::vec2(0.0f, 1.0f);
            case BOTTOM_CENTER: return glm::vec2(0.5f, 1.0f);
            case BOTTOM_RIGHT: return glm::vec2(1.0f, 1.0f);
        }
        std::unreachable();
    };

    glm::ivec2 absolutePos = position;

    auto pivotMul = layoutMultiplier(pivot);
    absolutePos.x -= static_cast<int>(static_cast<float>(size.x) * pivotMul.x);
    absolutePos.y -= static_cast<int>(static_cast<float>(size.y) * pivotMul.y);

    if (const auto& currentParent = this->parent.lock())
    {
        glm::vec2 anchorMul = layoutMultiplier(this->anchor);
        glm::ivec2 anchorOffset = glm::ivec2(
            static_cast<int>(static_cast<float>(currentParent->size.x) * anchorMul.x),
            static_cast<int>(static_cast<float>(currentParent->size.y) * anchorMul.y)
        );

        absolutePos += anchorOffset + currentParent->GetAbsolutePosition();
    }

    return absolutePos;
}

void Widget::SetSize(const glm::ivec2& newSize)
{
    size = newSize;
}

void Widget::HoverEntered()
{
    if (hoverEnteredCb)
        hoverEnteredCb(*this);
}

void Widget::HoverExited()
{
    if (hoverExitedCb)
        hoverExitedCb(*this);
}

void Widget::FocusedGained()
{
    if (focusGainedCb)
        focusGainedCb(*this);
}

void Widget::FocusLost()
{
    if (focusLostCb)
        focusLostCb(*this);
}

void Widget::Update(float dt)
{
    if (updateCb)
        updateCb(*this, dt);
}
