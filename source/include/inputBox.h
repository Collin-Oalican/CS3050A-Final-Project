#ifndef INPUT_BOX_H
#define INPUT_BOX_H

#include "button.h"
#include "renderer.h"
#include "widget.h"

#include <SDL3_ttf/SDL_ttf.h>
#include <SDL3/SDL.h>

class InputBox :public Button, public WidgetCreate<InputBox>
{
    friend class WidgetCreate<InputBox>;
public:
    using WidgetCreate<InputBox>::Create;

    virtual ~InputBox();

    virtual bool HandleEvent(const SDL_Event& event) override;
    virtual RenderInstanceParams RenderParams() override;
    void Render(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer);
    // virtual void Update(float dt) override;

    // virtual bool IsInside(const glm::ivec2& pos) const override;

    // virtual void SetColor(const glm::vec3& color) override;
    
    virtual void SetText(const std::string& newText);
    virtual void SetFontSize(int newSize);

	//override
	virtual void FocusedGained();
	virtual void FocusLost();

    // Text boxes can optionally have a press function
    virtual void SetPressFunction(PressFunction fn);
    virtual void SetUpInput(SDL_Window* window, std::string defaultText);
    virtual void SetOnReturn(std::function<void(std::string)> fn);

	std::string getContent();

protected:
    friend class Renderer;
    static inline Renderer* renderer = nullptr; // renderer should exist at this point lol

    // idk how much memory these need but this should be enough
    RenderBuffer vbo = RenderBuffer(1000000);
    RenderBuffer ebo = RenderBuffer(1000000);

    TTF_Text* text;
    std::string textString;
    std::string inputString;
	char * composition;
	int cursor;
	int selection_len;
    float fontSize = 24;
	SDL_Window* window;
	std::function<void(std::string)> onReturn;



    // size is not required for text boxes since it's determined automatically
    InputBox(const CreateInfo& info, const std::string& startingText = "");
};

#endif // TEXT_BOX_H
