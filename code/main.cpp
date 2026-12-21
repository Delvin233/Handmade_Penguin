#include <SDL3/SDL.h>

// c style use of static
#define internal static        // restricts it to the current file
#define local_persist static   // kinda like persist locally
#define global_variable static // a global variable... quite obvious

global_variable bool mRunning = true;
global_variable bool mFullscreen = false;

internal void
RenderBackground (SDL_Renderer *mRenderer)
{
  // Render a background
  SDL_SetRenderDrawColor (mRenderer, 0x4D, 0x4D, 0x4D, 0xFF);
  SDL_RenderClear (mRenderer);

  // SDL_RenderTexture (mRenderer, mTexture, nullptr, nullptr);
  SDL_RenderPresent (mRenderer);
}

bool
HandleEvents (SDL_Event *Event)
{
  bool shouldQuit = false;

  const bool *keyState = SDL_GetKeyboardState (nullptr);

  switch (Event->type)
    {
    case (SDL_EVENT_QUIT):
      {
        // mRunning = false;
        SDL_Log ("SDL_Quit"); // Lets say i quit with my system quit command/
                              // shortcut
        return shouldQuit = true;
      }
      break;
    case (SDL_EVENT_KEY_DOWN):
      {
        if (keyState[SDL_SCANCODE_ESCAPE] == true)
          {
            SDL_Log ("SDL_Quit");
            return shouldQuit = true;
          }
      }
      break;
    case SDL_EVENT_WINDOW_RESIZED:
      {
        SDL_Log ("width: %d, heigt: %d", Event->window.data1,
                 Event->window.data2);
      }
      break;
    }

  return shouldQuit;
}

// Entry Point
int
main (int argc, char *argV[])
{
  // Initalize subsystmes
  if (!SDL_Init (SDL_INIT_VIDEO))
    {
      SDL_Log ("Failed to initialize video: %s", SDL_GetError ());
    }

  SDL_Window *mWindow
      = SDL_CreateWindow ("Handmade", 320, 240, SDL_WINDOW_RESIZABLE);

  int w, h;
  SDL_GetWindowSize (mWindow, &w, &h);

  // SDL_Texture mTexture = SDL_CreateTextureFromSurface (mRenderer,
  // mSurface);

  if (mWindow)
    {
      // Kinda like vsync
      SDL_Delay (16);
      SDL_Renderer *mRenderer = SDL_CreateRenderer (mWindow, nullptr);

      if (mRenderer)
        {
          SDL_Surface *mSurface = SDL_LoadPNG ("../assets/catFight.png");
          SDL_SetWindowIcon (mWindow, mSurface);
          while (mRunning)
            {
              // Event to use
              SDL_Event Event;
              while (SDL_PollEvent (&Event))
                {
                  if (HandleEvents (&Event))
                    {
                      mRunning = false;
                    }
                }
              RenderBackground (mRenderer);
            }
        }
      else
        {
          // TODO: Logging
          SDL_Log ("err_msg: %s", SDL_GetError ());
        }
    }
  else
    {
      // TODO: logging
      SDL_Log ("err_msg: %s", SDL_GetError ());
    }

  // SDL_RenderClear (mRenderer);
  // SDL_DestroyRenderer (mRenderer);
  // SDL_DestroyWindow (mWindow);
  SDL_Quit ();
  return 0;
}
