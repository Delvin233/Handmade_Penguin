#include <SDL3/SDL.h>

#define static local_persist
#define static global_variable

struct Application
{
  SDL_Window *mWindow;
  SDL_Renderer *mRenderer;
  SDL_Surface *mSurface;
  bool mRunning = true;
  bool mFullscreen = false;

  // Event to use
  SDL_Event Event;

  // Constructor
  Application ()
  {
    // Initalize subsystmes
    if (!SDL_Init (SDL_INIT_VIDEO))
      {
        SDL_Log ("Failed to initialize video: %s", SDL_GetError ());
      }
    mWindow = SDL_CreateWindow ("Handmade", 320, 240, SDL_WINDOW_RESIZABLE);
    if (mWindow == nullptr)
      {
        SDL_Log ("err_msg: %s", SDL_GetError ());
      }

    int w, h;
    SDL_GetWindowSize (mWindow, &w, &h);

    mRenderer = SDL_CreateRenderer (mWindow, nullptr);

    if (mRenderer == nullptr)
      {
        SDL_Log ("err_msg: %s", SDL_GetError ());
      }
    else
      {
        SDL_Log ("To me, my RendererName: %s",
                 SDL_GetRendererName (mRenderer));
      }
    SDL_Surface *mSurface = SDL_LoadPNG ("../assets/catFight.png");
    SDL_SetWindowIcon (mWindow, mSurface);

    // SDL_Texture mTexture = SDL_CreateTextureFromSurface (mRenderer,
    // mSurface);
  };
  // Destructor
  ~Application ()
  {
    SDL_RenderClear (mRenderer);
    SDL_DestroyRenderer (mRenderer);
    SDL_DestroyWindow (mWindow);
    SDL_Quit ();
  };

  void
  Input ()
  {
    // setting  up keyboard state
    const bool *keyState = SDL_GetKeyboardState (nullptr);

    while (SDL_PollEvent (&Event))
      {
        switch (Event.type)
          {
          case (SDL_EVENT_QUIT):
            {
              mRunning = false;
            }
            break;
          case (SDL_EVENT_KEY_DOWN):
            {
              if (keyState[SDL_SCANCODE_ESCAPE] == true)
                {
                  mRunning = false;
                  SDL_Log ("SDL_Quit");
                }
            }
            break;
          case SDL_EVENT_WINDOW_RESIZED:
            {
              SDL_Log ("width: %d, heigt: %d", Event.window.data1,
                       Event.window.data2);
            }
            break;
          }
      }
  }
  void
  Update ()
  {
    // Update
  }
  void
  Render ()
  {
    // Render
    SDL_SetRenderDrawColor (mRenderer, 0x4D, 0x4D, 0x4D, 0xFF);
    SDL_RenderClear (mRenderer);

    // SDL_RenderTexture (mRenderer, mTexture, nullptr, nullptr);
    SDL_RenderPresent (mRenderer);
  }

  // Run everyframe
  void
  Tick ()
  {
    Input ();
    Update ();
    Render ();
  }

  void
  MainLoop ()
  {
    while (mRunning)
      {
        // kinda vsync
        SDL_Delay (16);
        Tick ();
      }
  }
};

// Entry Point
int
main (int argc, char *argV[])
{
  Application game;
  game.MainLoop ();

  return 0;
}
