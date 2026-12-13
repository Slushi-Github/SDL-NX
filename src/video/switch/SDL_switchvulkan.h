/*
  Simple DirectMedia Layer
  Copyright (C) 2024 Nintendo Switch Vulkan backend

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

#ifndef __SDL_SWITCHVULKAN_H__
#define __SDL_SWITCHVULKAN_H__

#if SDL_VIDEO_DRIVER_SWITCH && SDL_VIDEO_VULKAN

#include <switch.h>

#include "../../SDL_internal.h"
#include "../SDL_sysvideo.h"
#include "SDL_switchvideo.h"

int SWITCH_Vulkan_LoadLibrary(_THIS, const char *path);
void SWITCH_Vulkan_UnloadLibrary(_THIS);
SDL_bool SWITCH_Vulkan_GetInstanceExtensions(_THIS, SDL_Window *window, unsigned *count, const char **names);
SDL_bool SWITCH_Vulkan_CreateSurface(_THIS, SDL_Window *window, VkInstance instance, VkSurfaceKHR *surface);
void SWITCH_Vulkan_GetDrawableSize(_THIS, SDL_Window *window, int *w, int *h);

#endif /* SDL_VIDEO_DRIVER_SWITCH && SDL_VIDEO_VULKAN */

#endif /* __SDL_SWITCHVULKAN_H__ */

/* vi: set ts=4 sw=4 expandtab: */
