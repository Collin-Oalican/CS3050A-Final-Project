#include "client.h"

#include "gui.h"
#include "pane.h"
#include "renderer.h"
#include <SDL3/SDL_timer.h>

Client::Client()
{
    if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO | SDL_INIT_EVENTS))
    {
        SDL_Log("Error in init %s\n", SDL_GetError());
    }

    // these need to be before window creation
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 6);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);

    window = SDL_CreateWindow("catan-client", 640, 480, SDL_WINDOW_OPENGL);

    renderer = std::make_unique<Renderer>(window);
    auto mainPane = std::make_shared<Pane>();
    gui = std::make_unique<Gui>(mainPane);
}

Client::~Client()
{
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Client::Run()
{
    uint64_t t0 = SDL_GetPerformanceCounter();
    uint64_t perfFreq = SDL_GetPerformanceFrequency();
    while (running)
    {
        uint64_t t1 = SDL_GetPerformanceCounter();
        // Important: use this to make continuous animations, calculations etc,
        // independent of frame rate
        float deltaTime = static_cast<float>(t1 - t0) / static_cast<float>(perfFreq);
        t0 = t1;

        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;

            gui->HandleEvent(event);
        }

        gui->Update(deltaTime);

        RenderPipeline pipeline;
        pipeline.SetProgram("quad");

        RenderPass pass;
        pass.SetClearColor({0.0, 0.0, 0.0, 1.0});
        pass.Clear();
        pass.BindVertexBuffer(&renderer->UnitQuad());
        pass.BindPipeline(&pipeline);
        pass.Draw(6, 1, 0, 0);

        renderer->Submit(pass);

        SDL_GL_SwapWindow(window);
    }
}

std::string Client::ToString() const
{
	return "Client";
}

std::ostream & operator<<(std::ostream & _stream, const Client &client)
{
	_stream << client.ToString() << std::endl;
	return _stream;
}
