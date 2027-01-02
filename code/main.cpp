#include <SDL3/SDL.h>
#include <SDL3/SDL_gamepad.h>
#include <algorithm>
#include <cmath>
#include <sys/mman.h>

// c style use of static
#define internal static        // restricts it to the current file
#define local_persist static   // kinda like persist locally
#define global_variable static // a global variable... quite obvious

typedef int8_t int8;
typedef int16_t int16;
typedef int32_t int32;
typedef int64_t int64;

typedef uint8_t uint8;
typedef uint16_t uint16;
typedef uint32_t uint32;
typedef uint64_t uint64;

// Our Buffer
struct OffscreenBuffer
{
  SDL_Texture *BufferTexture; // Quite similar to  our bitmapinfo
  void *Memory;
  int Width;
  int Height;
  int Pitch;
  int BytesPerPixel;
};

// TODO: these are global for now
global_variable bool GlobalRunning = true;
global_variable bool mFullscreen = false;
global_variable OffscreenBuffer GlobalOffscreenBuffer;

// Joysticks

global_variable SDL_Gamepad *gamepad = nullptr;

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

internal void
RenderWeirdGradient (OffscreenBuffer Buffer, int XOffset, int YOffset)
{
  // TODO: lets see what the Optimizer does
  int Width = Buffer.Width;
  int Height = Buffer.Height;

  uint8 *Row = (uint8 *)Buffer.Memory;

  for (int Y = 0; Y < Buffer.Height; ++Y)
    {
      uint32 *Pixel = (uint32 *)Row;
      // uint8 *Pixel = Row;
      for (int X = 0; X < Buffer.Width; ++X)
        {
          // And now we write it once
          uint8 Blue = (X + XOffset);
          uint8 Green = (Y + YOffset);
          //            A              B            G             R
          // The * before the Pixel means were writing to Pixel
          // and then we do some postincrement after the operation is done
          *Pixel++ = (0xFF << 24 | (Blue << 16) | (Green << 8) | 0x00);
        }
      Row += Buffer.Pitch;
    }
}

internal void
SDLResizeTexture (OffscreenBuffer *Buffer, SDL_Renderer *renderer, int Width,
                  int Height)
{
  if (Buffer->Memory)
    {
      // free (BitmapMemory);
      munmap (Buffer->Memory,
              Buffer->Width * Buffer->Height * Buffer->BytesPerPixel);
      // SDL_free (Buffer->Memory);
    }
  if (Buffer->BufferTexture)
    {
      SDL_DestroyTexture (Buffer->BufferTexture);
    }
  Buffer->BufferTexture
      = SDL_CreateTexture (renderer, SDL_PIXELFORMAT_ABGR8888,
                           SDL_TEXTUREACCESS_STREAMING, Width, Height);

  // The width and height we're writing to
  Buffer->Width = Width;
  Buffer->Height = Height;
  Buffer->BytesPerPixel = 4;
  // void *BitmapMemory = malloc (Width * Height * 4);
  Buffer->Memory
      = mmap (0, Width * Height * Buffer->BytesPerPixel,
              PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANON, -1, 0);
  // = SDL_malloc (Width * Height * Buffer->BytesPerPixel);

  // Pitch computation
  Buffer->Pitch = Width * Buffer->BytesPerPixel;
}

internal void
SDLUpdateWindow (OffscreenBuffer Buffer, SDL_Renderer *renderer)
{
  SDL_UpdateTexture (Buffer.BufferTexture, nullptr, Buffer.Memory,
                     Buffer.Width * Buffer.BytesPerPixel);
  SDL_RenderTexture (renderer, Buffer.BufferTexture, nullptr, nullptr);
  SDL_RenderPresent (renderer);
}

internal void
SDLRenderBackground (SDL_Renderer *mRenderer)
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
        SDL_Log ("SDL_Quit"); // Lets say i quit with my system quit command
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
        // When a user changes the size of a screen, we want to call our resize
        // texture function
        SDL_Window *window = SDL_GetWindowFromID (Event->window.windowID);
        SDL_Renderer *renderer = SDL_GetRenderer (window);

        SDLResizeTexture (&GlobalOffscreenBuffer, renderer,
                          Event->window.data1, Event->window.data2);
        SDL_Log ("width: %d, heigt: %d", Event->window.data1,
                 Event->window.data2);
      }
      break;
    }

  return shouldQuit;
}

// Gamepad
SDL_Gamepad *
findGamepad ()
{
  int count = 0;
  SDL_JoystickID *ids = SDL_GetGamepads (&count);

  // SDL_Gamepad *gamepad = count > 0 ? SDL_OpenGamepad (ids[0]) : nullptr;

  if (count > 0)
    {
      gamepad = SDL_OpenGamepad (ids[0]);
      SDL_Log ("connected: %s", SDL_GetGamepadName (gamepad));
    }
  SDL_free (ids);

  return gamepad;
}

float
getAxis (SDL_Gamepad *gamepad, SDL_GamepadAxis axis)
{
  const float DEADZONE = 0.2f;
  float value = SDL_GetGamepadAxis (gamepad, axis) / 32767.0f;

  value = std::clamp (value, -1.0f, 1.0f);
  if (std::abs (value) < DEADZONE)
    {
      return 0.0f;
    }

  // Rescaling
  float sign;
  if (value < 0.0f)
    {
      sign = -1.0f;
    }
  else
    {
      sign = 1.0f;
    }

  return sign * ((std::abs (value) - DEADZONE) / (1.0f - DEADZONE));
}

// Entry Point
int
main (int argc, char *argV[])
{
  // Initalize subsystmes
  if (!SDL_Init (SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
    {
      SDL_Log ("Failed to initialize: %s", SDL_GetError ());
    }

  SDL_Window *mWindow
      = SDL_CreateWindow ("Handmade", 640, 480, SDL_WINDOW_RESIZABLE);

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

          // Window Icon
          SDL_Surface *mSurface = SDL_LoadPNG ("../assets/catFight.png");
          SDL_SetWindowIcon (mWindow, mSurface);

          int Width, Height;

          SDL_GetWindowSize (mWindow, &Width, &Height);
          SDLResizeTexture (&GlobalOffscreenBuffer, mRenderer, Width, Height);

          // HACK: Aspect ratio correction
          SDL_SetRenderLogicalPresentation (mRenderer, Width, Height,
                                            SDL_LOGICAL_PRESENTATION_STRETCH);
          int XOffset = 0;
          int YOffset = 0;

          while (GlobalRunning)
            {
              // Event to use
              SDL_Event Event;
              while (SDL_PollEvent (&Event))
                {
                  if (HandleEvents (&Event))
                    {
                      GlobalRunning = false;
                    }

                  // Joysticks
                  switch (Event.type)
                    {
                    case SDL_EVENT_GAMEPAD_ADDED:
                      {
                        if (!gamepad)
                          {
                            gamepad = SDL_OpenGamepad (Event.gdevice.which);
                            SDL_Log ("connected: %s",
                                     SDL_GetGamepadName (gamepad));
                          }
                      }
                      break;
                    case SDL_EVENT_GAMEPAD_REMOVED:
                      {
                        if (gamepad
                            && Event.gdevice.which
                                   == SDL_GetGamepadID (gamepad))
                          {
                            SDL_CloseGamepad (gamepad);
                            gamepad = findGamepad ();
                          }
                      }
                      break;
                    }
                }
              if (gamepad)
                {
                  bool Up = SDL_GetGamepadButton (gamepad,
                                                  SDL_GAMEPAD_BUTTON_DPAD_UP);

                  bool Down = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_DPAD_DOWN);

                  bool Left = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_DPAD_LEFT);

                  bool Right = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_DPAD_RIGHT);

                  bool Start = SDL_GetGamepadButton (gamepad,
                                                     SDL_GAMEPAD_BUTTON_START);

                  bool Back = SDL_GetGamepadButton (gamepad,
                                                    SDL_GAMEPAD_BUTTON_BACK);

                  bool LeftShoulder = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_LEFT_SHOULDER);

                  bool RightShoulder = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_RIGHT_SHOULDER);

                  bool AButton = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_SOUTH);

                  bool BButton = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_EAST);

                  bool XButton = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_WEST);

                  bool YButton = SDL_GetGamepadButton (
                      gamepad, SDL_GAMEPAD_BUTTON_NORTH);

                  // Sint16 LeftStickX
                  //     = SDL_GetGamepadAxis (gamepad,
                  //     SDL_GAMEPAD_AXIS_LEFTX);
                  // Sint16 LeftStickY
                  //     = SDL_GetGamepadAxis (gamepad,
                  //     SDL_GAMEPAD_AXIS_LEFTY);

                  // Left stick  deadzone
                  float moveLeftX = getAxis (gamepad, SDL_GAMEPAD_AXIS_LEFTX);
                  float moveLeftY = getAxis (gamepad, SDL_GAMEPAD_AXIS_LEFTY);

                  // Sint16 RightStickX
                  //     = SDL_GetGamepadAxis (gamepad,
                  //     SDL_GAMEPAD_AXIS_RIGHTX);
                  // Sint16 RightStickY
                  //     = SDL_GetGamepadAxis (gamepad,
                  //     SDL_GAMEPAD_AXIS_RIGHTY);

                  // Right stick  deadzone
                  float moveRightX
                      = getAxis (gamepad, SDL_GAMEPAD_AXIS_RIGHTX);
                  float moveRightY
                      = getAxis (gamepad, SDL_GAMEPAD_AXIS_RIGHTY);

                  //  Triggers
                  // Sint16 LeftTrigger = SDL_GetGamepadAxis (
                  //     gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
                  // Sint16 RightTrigger = SDL_GetGamepadAxis (
                  //     gamepad, SDL_GAMEPAD_AXIS_RIGHT_TRIGGER);

                  // Some Trigger Deadzones
                  float LeftTrig
                      = getAxis (gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);
                  float RightTrig
                      = getAxis (gamepad, SDL_GAMEPAD_AXIS_LEFT_TRIGGER);

                  // do something  with out binding
                  if (moveLeftX)
                    {
                      YOffset += 2;
                    }
                  if (moveRightY)
                    {
                      ++XOffset;
                    }
                }

              RenderWeirdGradient (GlobalOffscreenBuffer, XOffset, YOffset);
              SDLUpdateWindow (GlobalOffscreenBuffer, mRenderer);

              // XOffset += 2;
              // YOffset++;
              // ++XOffset;
              // YOffset += 2;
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
