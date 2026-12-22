/**
 * @file        ui/surface_mac.cpp
 * @brief       macOS CAMetalLayer surface backed by SDL3 Metal view
 *
 * @license     BSD 3-Clause License
 *              See LICENSE file in the root for full license text.
 */

#include <rex/ui/surface_mac.h>

namespace rex {
namespace ui {

MacOSMetalLayerSurface::MacOSMetalLayerSurface(SDL_Window* window) : window_(window) {
  if (window_) {
    metal_view_ = SDL_Metal_CreateView(window_);
    if (metal_view_) {
      layer_ = SDL_Metal_GetLayer(metal_view_);
    }
  }
}

MacOSMetalLayerSurface::~MacOSMetalLayerSurface() {
  if (metal_view_) {
    SDL_Metal_DestroyView(metal_view_);
    metal_view_ = nullptr;
    layer_ = nullptr;
  }
}

bool MacOSMetalLayerSurface::GetSizeImpl(uint32_t& width_out, uint32_t& height_out) const {
  if (!window_ || !layer_) {
    return false;
  }
  int width = 0;
  int height = 0;
  if (!SDL_GetWindowSizeInPixels(window_, &width, &height) || width <= 0 || height <= 0) {
    return false;
  }
  width_out = static_cast<uint32_t>(width);
  height_out = static_cast<uint32_t>(height);
  return true;
}

}  // namespace ui
}  // namespace rex
