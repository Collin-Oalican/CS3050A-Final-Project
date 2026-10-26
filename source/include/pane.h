#ifndef PANE_H
#define PANE_H

#include "widget.h"

class Pane : public Widget
{
public:
    Pane() = default;
    virtual ~Pane() = default;

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual void Update(float dt) override;
};

#endif // PANE_H
