/*
  Simple DirectMedia Layer
  Copyright (C) 1997-2018 Sam Lantinga <slouken@libsdl.org>

  This software is provided 'as-is', without any express or implied
  warranty.  In no event will the authors be held liable for any damages
  arising from the use of this software.

  Permission is granted to anyone to use this software for any purpose,
  including commercial applications, and to alter it and redistribute it
  freely, subject to the following restrictions:

  1. The origin of this software must not be misrepresented; you must not
     claim that you wrote the original software. If you use this software
     in a product, an acknowledgment in the product documentation would be
     appreciated but is not required.
  2. Altered source versions must be plainly marked as such, and must not be
     misrepresented as being the original software.
  3. This notice may not be removed or altered from any source distribution.
*/

#ifndef __SDL_SWITCHVIDEO_H__
#define __SDL_SWITCHVIDEO_H__

#if SDL_VIDEO_DRIVER_SWITCH

#include <switch.h>

#include "../../SDL_internal.h"
#include "../SDL_sysvideo.h"

#include "SDL_egl.h"

#if SDL_VIDEO_VULKAN
/* mesa-switch NVK is built loaderless with VK_NN_vi_surface (libnx NWindow). */
#ifndef VK_USE_PLATFORM_VI_NN
#define VK_USE_PLATFORM_VI_NN
#endif
#ifndef VK_NO_PROTOTYPES
#define VK_NO_PROTOTYPES
#endif
#include "../khronos/vulkan/vulkan.h"
#endif

typedef struct SDL_WindowData
{
    EGLSurface egl_surface;

#if SDL_VIDEO_VULKAN
    VkSurfaceKHR vulkan_surface;
#endif
} SDL_WindowData;

int SWITCH_VideoInit(_THIS);
void SWITCH_VideoQuit(_THIS);
void SWITCH_GetDisplayModes(_THIS, SDL_VideoDisplay *display);
int SWITCH_SetDisplayMode(_THIS, SDL_VideoDisplay *display, SDL_DisplayMode *mode);
int SWITCH_CreateWindow(_THIS, SDL_Window *window);
int SWITCH_CreateWindowFrom(_THIS, SDL_Window *window, const void *data);
void SWITCH_SetWindowTitle(_THIS, SDL_Window *window);
void SWITCH_SetWindowIcon(_THIS, SDL_Window *window, SDL_Surface *icon);
void SWITCH_SetWindowPosition(_THIS, SDL_Window *window);
void SWITCH_SetWindowSize(_THIS, SDL_Window *window);
void SWITCH_ShowWindow(_THIS, SDL_Window *window);
void SWITCH_HideWindow(_THIS, SDL_Window *window);
void SWITCH_RaiseWindow(_THIS, SDL_Window *window);
void SWITCH_MaximizeWindow(_THIS, SDL_Window *window);
void SWITCH_MinimizeWindow(_THIS, SDL_Window *window);
void SWITCH_RestoreWindow(_THIS, SDL_Window *window);
void SWITCH_SetWindowGrab(_THIS, SDL_Window *window, SDL_bool grabbed);
void SWITCH_DestroyWindow(_THIS, SDL_Window *window);
void SWITCH_PumpEvents(_THIS);

#if SDL_VIDEO_VULKAN
int SWITCH_Vulkan_LoadLibrary(_THIS, const char *path);
void SWITCH_Vulkan_UnloadLibrary(_THIS);
SDL_bool SWITCH_Vulkan_GetInstanceExtensions(_THIS, SDL_Window *window, unsigned *count, const char **names);
SDL_bool SWITCH_Vulkan_CreateSurface(_THIS, SDL_Window *window, VkInstance instance, VkSurfaceKHR *surface);
void SWITCH_Vulkan_GetDrawableSize(_THIS, SDL_Window *window, int *w, int *h);
#endif

#endif /* SDL_VIDEO_DRIVER_SWITCH */
#endif /* __SDL_SWITCHVIDEO_H__ */

/* vi: set ts=4 sw=4 expandtab: */
