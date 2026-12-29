#include <SDL3/SDL.h>
#include <SDL3/SDL_render.h>
#include <cstdlib>
#include <stdlib.h>

// c style use of static
#define internal static        // restricts it to the current file
#define local_persist static   // kinda like persist locally
#define global_variable static // a global variable... quite obvious

global_variable bool mRunning = true;
global_variable bool mFullscreen = false;

// For Width and Height
struct sdl_window_dimension
{
  int Width;
  int Height;
};
sdl_window_dimension
SDLGetWindowDimension (SDL_Window *Window)
{
  sdl_window_dimension Dimension;
  SDL_GetWindowSize (Window, &Dimension.Width, &Dimension.Height);

  return (Dimension);
}

// might change name to offscreen_buffer_info
struct BackBufferInfo
{
  SDL_Texture *BackTexture;
  void *Memory;
  int Width;
  int Height;
  int Pitch;
};

global_variable BackBufferInfo GlobalBackBuffer;

internal void
ResizeTexture (SDL_Renderer *renderer, BackBufferInfo *Buffer, int Width,
               int Height)
{
  if (Buffer->BackTexture)
    {
      SDL_DestroyTexture (Buffer->BackTexture);
    }
  if (Buffer->Memory)
    {
      free (Buffer->Memory);
    }
  SDL_Texture *Texture
      = SDL_CreateTexture (renderer, SDL_PIXELFORMAT_RGBA8888,
                           SDL_TEXTUREACCESS_STREAMING, Width, Height);
  void *Pixels = malloc (Width * Height * 4);
}

// Im gussing this is manual.....
// I kinda feel like using the loop and SDL_RenderPresent calls work...
// yuhhhh.. thats a lot of work lol... this would be better
internal void
UpdateWindow (SDL_Renderer *renderer, BackBufferInfo Buffer)
{
  SDL_UpdateTexture (Buffer.BackTexture, nullptr, Buffer.Memory, Buffer.Pitch);
  SDL_RenderTexture (renderer, Buffer.BackTexture, nullptr, nullptr);
  SDL_RenderPresent (renderer);
}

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
HandleEvents (SDL_Event *Event, SDL_Window *window, int Width, int Height)
{
  bool shouldQuit = false;

  const bool *keyState = SDL_GetKeyboardState (nullptr);

  switch (Event->type)
    {
    case (SDL_EVENT_QUIT):
      {
        SDL_Log ("SDL_Quit"); // Lets say i quit with my system quit command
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
        SDL_GetWindowSize (window, &Width, &Height);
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

  // int w, h;
  // SDL_GetWindowSize (mWindow, &w, &h);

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

          int Width, Height;

          while (mRunning)
            {
              // Event to use
              SDL_Event Event;
              while (SDL_PollEvent (&Event))
                {
                  if (HandleEvents (&Event, mWindow, Width, Height))
                    {
                      mRunning = false;
                    }
                }
              // RenderBackground (
              //     mRenderer); // Id keep this just for now TODO: remove
              //     later
              UpdateWindow (mRenderer, GlobalBackBuffer);
              // ResizeTexture (mRenderer, GlobalBackBuffer, w, h);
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

  // NOTE: Since we're using Casey's style,
  // closing the window destorys all of these for us
  // Might not be the case, hence some DEBUG later
  //
  // SDL_RenderClear (mRenderer);
  // SDL_DestroyRenderer (mRenderer);
  // SDL_DestroyWindow (mWindow);
  SDL_Quit ();
  return 0;
}
