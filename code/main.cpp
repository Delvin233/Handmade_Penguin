#include <SDL3/SDL.h>

int
main (int argc, char *argV[])
{
  // Initalize subsystmes
  if (!SDL_Init (SDL_INIT_VIDEO))
    {
      SDL_Log ("Failed to initialize video: %s", SDL_GetError ());
      return -1;
    }
  SDL_Window *mWindow
      = SDL_CreateWindow ("Handmade", 320, 240, SDL_WINDOW_RESIZABLE);
  SDL_Renderer *mRenderer = SDL_CreateRenderer (mWindow, nullptr);
  // SDL_Surface mSurface = SDL_LoadPNG (const char *file);
  // SDL_Texture *mTexture
  //     = SDL_CreateTexture (mRenderer, SDL_PixelFormat format,
  //                          SDL_TextureAccess access, int w, int h);
  bool mRunning = true;

  // Main Loop
  while (mRunning)
    {
      // kinda vsync
      SDL_Delay (16);

      // Input
      // setting  up keyboard state
      const bool *keyState = SDL_GetKeyboardState (nullptr);
      SDL_Event Event;

      while (SDL_PollEvent (&Event))
        {
          switch (Event.type)
            {
            case (SDL_EVENT_QUIT):
              {
                mRunning = false;
                break;
              }
            case (SDL_EVENT_KEY_DOWN):
              {
                if (keyState[SDL_SCANCODE_ESCAPE] == true)
                  {
                    mRunning = false;
                  }
                break;
              }
            }
        }
      // Update
      // Render
      SDL_SetRenderDrawColor (mRenderer, 0x4D, 0x4D, 0x4D, 0xFF);
      SDL_RenderClear (mRenderer);

      SDL_RenderPresent (mRenderer);
    }
  SDL_DestroyRenderer (mRenderer);
  SDL_DestroyWindow (mWindow);
  SDL_Quit ();
  return 0;
}
