#include "inputBox.h"

#include "SDL3_ttf/SDL_ttf.h"
#include "renderer.h"

#include <glad/glad.h>
#include <iostream>

InputBox::~InputBox()
{
    TTF_DestroyText(text);
}

bool InputBox::HandleEvent(const SDL_Event& event)
{ 
	if (event.type == SDL_EVENT_TEXT_INPUT)
	{
		inputString += event.text.text;
		SetText(inputString);
		return 1;
	}
	if (event.type == SDL_EVENT_KEY_DOWN)
	{
		if (event.key.key == SDLK_ESCAPE)
		{
			SDL_StopTextInput(window);
		}
		else if (event.key.key == SDLK_RETURN)
		{
			SDL_StopTextInput(window);
			//callback
			if (onReturn)
			{
				onReturn(inputString);
			}
		}
		else if (event.key.key == SDLK_BACKSPACE)
		{
			if(inputString.size() >= 1)
				inputString = inputString.substr(0,inputString.size()-1);
			SetText(inputString);
			
		}
	}
	if (inputString == "")
	{
		std::cout<<textString<<std::endl;
		SetText(textString);
	}
	/*
	else if (event.type == SDL_EVENT_TEXT_EDITING)
	{
		std::cout<<"edit"<<std::endl;
		std::cout<<event.edit.text<<std::endl;
		std::cout<<event.edit.start<<std::endl;
		std::cout<<event.edit.length<<std::endl;
		composition = event.edit.text;
		cursor = event.edit.start;
		selection_len = event.edit.length;
		return 1;
	}
	*/
	if (!pressFunction)
        if (auto p = parent.lock())
            return p->HandleEvent(event);


    return Button::HandleEvent(event);
}

Widget::RenderInstanceParams InputBox::RenderParams()
{
    TTF_GetTextSize(text, &size.x, &size.y);
    RenderInstanceParams params {
        .position = GetAbsolutePosition(),
        .size = this->size,
        .color = bgColor,
        .cornerRounding = this->cornerRounding,
        .widgetType = Type::TEXT
    };
    return params;
}

void InputBox::Render(const RenderPipeline* pipeline, RenderBuffer& instanceBuffer)
{
    TTF_GLAtlasDrawSequence* sequence = TTF_GetGLTextDrawData(text);

    for (auto* seq = sequence; seq; seq = seq->next)
    {
        auto params = RenderParams();

        uint32_t texHandle = 0;
        if (seq->atlas_texture)
            texHandle = seq->atlas_texture;

        // TODO: Fix the synchronization LOL
        instanceBuffer.WaitFence();
        vbo.WaitFence();
        ebo.WaitFence();
        instanceBuffer.Upload(&params, sizeof(params), 0);
        vbo.Upload(seq->vertices, seq->num_vertices * sizeof(TTF_GLAtlasDrawVertex), 0);
        ebo.Upload(seq->indices, seq->num_indices * sizeof(uint16_t), 0);
        
        GLuint vao = renderer->vao;
        glVertexArrayElementBuffer(vao, ebo.handle);

        auto pass = RenderPass()
            .BindPipeline(pipeline)
            .BindTexture(0, texHandle)
            .PushConstant(0, renderer->Projection())
            .BindStorageBuffer(1, &instanceBuffer)
            .BindStorageBuffer(2, &vbo)
            .DrawIndexed(seq->num_indices, 1, 0, 0, 0);

        renderer->Submit(pass);
        instanceBuffer.SetFence();
        vbo.SetFence();
        ebo.SetFence();
    }
}

void InputBox::SetText(const std::string& newText)
{
    TTF_SetTextString(text, newText.c_str(), newText.length());
}

void InputBox::SetFontSize(int newSize)
{
    TTF_SetTextFont(text, renderer->GetFont(newSize));
    const int screenSizeX = 640; // TODO: ui scaling and stuff
    TTF_SetTextWrapWidth(text, screenSizeX);
}


void InputBox::FocusedGained()
{
	Widget::FocusedGained();
	SDL_StartTextInput(window);
}
void InputBox::FocusLost()
{
	Widget::FocusLost();
	SDL_StopTextInput(window);
	if (inputString.size() == 0)
	{
		std::cout<<textString<<std::endl;
		SetText(textString);
	}
	else
	{
		SetText(inputString);
	}
}

std::string InputBox::getContent()
{
	return inputString;
}

void InputBox::SetUpInput(SDL_Window* _window, std::string defaultText)
{
	textString = defaultText;
	SetText(defaultText);
	window = _window;
}
void InputBox::SetPressFunction(PressFunction fn)
{
    pressFunction = fn;
}

void InputBox::SetOnReturn(std::function<void(std::string)> fn)
{
    onReturn = fn;
}

InputBox::InputBox(const CreateInfo& info, const std::string& startingText)
    : Button(info, nullptr), textString(startingText)
{
    text = TTF_CreateText(renderer->textEngine, renderer->GetFont(24), textString.c_str(), textString.length());
}
