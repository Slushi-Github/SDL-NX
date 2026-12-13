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

/*
 * Vulkan support for the Nintendo Switch video driver.
 *
 * mesa-switch builds NVK loaderless: libvulkan.a is linked into the NRO and
 * exports the ICD entry point vk_icdGetInstanceProcAddr() instead of a Vulkan
 * loader. We expose that entry point through SDL's vkGetInstanceProcAddr slot
 * and create the swapchain surface with VK_NN_vi_surface on libnx's default
 * NWindow.
 */

#include "../../SDL_internal.h"

#if SDL_VIDEO_DRIVER_SWITCH && SDL_VIDEO_VULKAN

#include "SDL_switchvideo.h"
#include "SDL_switchvulkan.h"
#include "../SDL_vulkan_internal.h"

#include <switch.h>

/* Provided by libvulkan.a (NVK). Not declared by the Khronos headers because
   SDL builds with VK_NO_PROTOTYPES.

   vkGetInstanceProcAddr is the archive's loaderless shim. Besides forwarding to
   the ICD, it provides the entry points a real loader would supply (notably
   vkGetDeviceProcAddr) and its constructor sets NVK's
   NVK_I_WANT_A_BROKEN_VULKAN_DRIVER default, which is what makes the Switch's
   GM20B (integrated Maxwell) show up in vkEnumeratePhysicalDevices(). Without
   that object linked NVK enumerates zero devices. vk_icdGetInstanceProcAddr is
   kept as a fallback for a bare ICD.

   Both are weak on purpose: liblime.a always carries Vulkan support, but apps
   that do not pass -Dlime_vulkan never link libvulkan.a. A weak reference
   keeps the archive out of those links, and the check below makes
   SDL_Vulkan_LoadLibrary() fail cleanly so Lime falls back to OpenGL. */
extern VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vkGetInstanceProcAddr(VkInstance instance, const char *pName) __attribute__((weak));
extern VKAPI_ATTR PFN_vkVoidFunction VKAPI_CALL vk_icdGetInstanceProcAddr(VkInstance instance, const char *pName) __attribute__((weak));

static const char *const switch_vulkan_extensions[] = {
    VK_KHR_SURFACE_EXTENSION_NAME,
    VK_NN_VI_SURFACE_EXTENSION_NAME,
};

int
SWITCH_Vulkan_LoadLibrary(_THIS, const char *path)
{
    PFN_vkGetInstanceProcAddr getInstanceProcAddr;
    PFN_vkEnumerateInstanceExtensionProperties enumerateExtensions;
    VkExtensionProperties *extensions;
    Uint32 extensionCount = 0;
    Uint32 i;
    SDL_bool hasSurfaceExtension = SDL_FALSE;
    SDL_bool hasViSurfaceExtension = SDL_FALSE;

    (void) path;

    if (_this->vulkan_config.loader_handle) {
        return SDL_SetError("Vulkan already loaded");
    }

    /* Prefer the loaderless shim: it also pulls in the archive object whose
       constructor configures NVK for the Switch GPU. */
    getInstanceProcAddr = (PFN_vkGetInstanceProcAddr) vkGetInstanceProcAddr;

    if (getInstanceProcAddr == NULL) {
        getInstanceProcAddr = (PFN_vkGetInstanceProcAddr) vk_icdGetInstanceProcAddr;
    }

    if (getInstanceProcAddr == NULL) {
        return SDL_SetError("Vulkan driver (libvulkan.a) was not linked into this executable");
    }

    /* No dynamic loader: resolve entry points through the NVK shim/ICD. */
    _this->vulkan_config.vkGetInstanceProcAddr = getInstanceProcAddr;

    enumerateExtensions = (PFN_vkEnumerateInstanceExtensionProperties)
        getInstanceProcAddr(VK_NULL_HANDLE, "vkEnumerateInstanceExtensionProperties");
    if (!enumerateExtensions) {
        return SDL_SetError("Could not resolve vkEnumerateInstanceExtensionProperties");
    }
    _this->vulkan_config.vkEnumerateInstanceExtensionProperties = enumerateExtensions;

    extensions = SDL_Vulkan_CreateInstanceExtensionsList(enumerateExtensions, &extensionCount);
    if (extensions == NULL) {
        return -1;
    }

    for (i = 0; i < extensionCount; ++i) {
        if (SDL_strcmp(VK_KHR_SURFACE_EXTENSION_NAME, extensions[i].extensionName) == 0) {
            hasSurfaceExtension = SDL_TRUE;
        } else if (SDL_strcmp(VK_NN_VI_SURFACE_EXTENSION_NAME, extensions[i].extensionName) == 0) {
            hasViSurfaceExtension = SDL_TRUE;
        }
    }
    SDL_free(extensions);

    if (!hasSurfaceExtension) {
        return SDL_SetError("NVK does not implement the " VK_KHR_SURFACE_EXTENSION_NAME " extension");
    }
    if (!hasViSurfaceExtension) {
        return SDL_SetError("NVK does not implement the " VK_NN_VI_SURFACE_EXTENSION_NAME " extension");
    }

    SDL_strlcpy(_this->vulkan_config.loader_path, "libvulkan.a (mesa-switch NVK)",
                SDL_arraysize(_this->vulkan_config.loader_path));
    /* Static build: non-NULL loader_handle marks the "library" as loaded. */
    _this->vulkan_config.loader_handle = (void *) getInstanceProcAddr;

    return 0;
}

void
SWITCH_Vulkan_UnloadLibrary(_THIS)
{
    /* Nothing to unload: the driver is part of the executable. */
    _this->vulkan_config.vkGetInstanceProcAddr = NULL;
    _this->vulkan_config.vkEnumerateInstanceExtensionProperties = NULL;
    _this->vulkan_config.loader_handle = NULL;
    _this->vulkan_config.loader_path[0] = '\0';
}

SDL_bool
SWITCH_Vulkan_GetInstanceExtensions(_THIS,
                                    SDL_Window *window,
                                    unsigned *count,
                                    const char **names)
{
    (void) window;

    return SDL_Vulkan_GetInstanceExtensions_Helper(count, names,
                                                   SDL_arraysize(switch_vulkan_extensions),
                                                   switch_vulkan_extensions);
}

SDL_bool
SWITCH_Vulkan_CreateSurface(_THIS,
                            SDL_Window *window,
                            VkInstance instance,
                            VkSurfaceKHR *surface)
{
    SDL_WindowData *window_data = (SDL_WindowData *) window->driverdata;
    PFN_vkCreateViSurfaceNN createViSurface;
    VkViSurfaceCreateInfoNN createInfo;
    VkResult result;

    if (!_this->vulkan_config.loader_loaded || !_this->vulkan_config.vkGetInstanceProcAddr) {
        return SDL_SetError("Vulkan is not loaded");
    }

    createViSurface = (PFN_vkCreateViSurfaceNN)
        _this->vulkan_config.vkGetInstanceProcAddr(instance, "vkCreateViSurfaceNN");
    if (!createViSurface) {
        return SDL_SetError("Vulkan driver does not provide vkCreateViSurfaceNN");
    }

    SDL_zero(createInfo);
    createInfo.sType = VK_STRUCTURE_TYPE_VI_SURFACE_CREATE_INFO_NN;
    createInfo.window = nwindowGetDefault();

    result = createViSurface(instance, &createInfo, NULL, surface);
    if (result != VK_SUCCESS) {
        return SDL_SetError("vkCreateViSurfaceNN failed: %s",
                            SDL_Vulkan_GetResultString(result));
    }

    if (window_data) {
        window_data->vulkan_surface = *surface;
    }

    return SDL_TRUE;
}

void
SWITCH_Vulkan_GetDrawableSize(_THIS, SDL_Window *window, int *w, int *h)
{
    u32 width = 0;
    u32 height = 0;

    (void) _this;

    if (R_SUCCEEDED(nwindowGetDimensions(nwindowGetDefault(), &width, &height))) {
        if (w) {
            *w = (int) width;
        }
        if (h) {
            *h = (int) height;
        }
        return;
    }

    if (w) {
        *w = window->w;
    }
    if (h) {
        *h = window->h;
    }
}

#endif /* SDL_VIDEO_DRIVER_SWITCH && SDL_VIDEO_VULKAN */

/* vi: set ts=4 sw=4 expandtab: */
