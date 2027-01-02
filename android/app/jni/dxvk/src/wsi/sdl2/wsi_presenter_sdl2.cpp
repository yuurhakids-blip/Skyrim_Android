#include "../wsi_presenter.h"

#include <SDL2/SDL.h>
#include <SDL2/SDL_vulkan.h>
#include <SDL2/SDL_syswm.h>

#include <wsi/native_wsi.h>

#include "wsi_native_surface.h"

#ifdef __ANDROID__
// VK_KHR_android_surface by hand: the NDK's vulkan_android.h is newer than
// dxvk's Vulkan headers.
namespace {
  struct AndroidSurfaceCreateInfo {
    VkStructureType sType;
    const void*     pNext;
    VkFlags         flags;
    void*           window;
  };
  typedef VkResult (VKAPI_PTR *PFN_CreateAndroidSurface)(
    VkInstance, const AndroidSurfaceCreateInfo*, const VkAllocationCallbacks*, VkSurfaceKHR*);
}
#endif

namespace dxvk::wsi {

  VkResult createSurface(
          HWND                hWindow,
    const Rc<vk::InstanceFn>& vki,
          VkSurfaceKHR*       pSurface) {
#ifdef __ANDROID__
    NativeSurface ns;
    if (nativeSurface(hWindow, &ns)) {
      auto create = reinterpret_cast<PFN_CreateAndroidSurface>(
        vki->sym("vkCreateAndroidSurfaceKHR"));
      if (!create)
        return VK_ERROR_EXTENSION_NOT_PRESENT;
      AndroidSurfaceCreateInfo info = { VkStructureType(1000008000), nullptr, 0, ns.window };
      return create(vki->instance(), &info, nullptr, pSurface);
    }
#endif
    // Port: fromHwnd() uses portWindowOverride when set (game passes fake
    // guest HWND to CreateDevice).
    SDL_Window* window = fromHwnd(hWindow);
    fprintf(stderr, "DXVK WSI: createSurface hWindow=%p -> window=%p\n", (void*)hWindow, (void*)window);

#ifdef __ANDROID__
    // Port: create the main window's VkSurfaceKHR ourselves instead of
    // SDL_Vulkan_CreateSurface, because SDL would call the system libvulkan's
    // vkGetInstanceProcAddr with an instance created by the custom Turnip
    // driver in libadrenotools' isolated namespace.
    if (window) {
      SDL_SysWMinfo wmInfo;
      SDL_VERSION(&wmInfo.version);
      bool gotWMInfo = SDL_GetWindowWMInfo(window, &wmInfo);
      fprintf(stderr, "DXVK WSI: SDL_GetWindowWMInfo=%d subsystem=%d android.window=%p\n",
              gotWMInfo, (int)wmInfo.subsystem, wmInfo.info.android.window);
      if (gotWMInfo &&
          wmInfo.subsystem == SDL_SYSWM_ANDROID &&
          wmInfo.info.android.window) {
        auto create = reinterpret_cast<PFN_CreateAndroidSurface>(
          vki->sym("vkCreateAndroidSurfaceKHR"));
        if (!create) {
          fprintf(stderr, "DXVK WSI: vkCreateAndroidSurfaceKHR not found\n");
          return VK_ERROR_EXTENSION_NOT_PRESENT;
        }
        AndroidSurfaceCreateInfo info = { VkStructureType(1000008000), nullptr, 0,
          static_cast<void*>(wmInfo.info.android.window) };
        VkResult result = create(vki->instance(), &info, nullptr, pSurface);
        fprintf(stderr, "DXVK WSI: vkCreateAndroidSurfaceKHR -> %d\n", (int)result);
        return result;
      }
    }
#endif

    return SDL_Vulkan_CreateSurface(window, vki->instance(), pSurface)
         ? VK_SUCCESS
         : VK_ERROR_OUT_OF_HOST_MEMORY;
  }

}