#include "client.h"

#include "gui.cpp"
#include "renderer.h"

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
}

Client::~Client()
{
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void Client::Run()
{
    while (running)
    {
        SDL_Event event;
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                running = false;
        }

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
