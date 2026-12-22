#pragma once
/**
 * @file        ui/surface_mac.h
 * @brief       macOS CAMetalLayer surface backed by SDL3 Metal view
 *
 * @license     BSD 3-Clause License
 *              See LICENSE file in the root for full license text.
 */

#include <SDL3/SDL.h>
#include <SDL3/SDL_metal.h>

#include <rex/ui/surface.h>

namespace rex {
namespace ui {

class MacOSMetalLayerSurface final : public Surface {
 public:
  explicit MacOSMetalLayerSurface(SDL_Window* window);
  ~MacOSMetalLayerSurface() override;

  TypeIndex GetType() const override { return kTypeIndex_MacOSMetalLayer; }
  const void* layer() const { return layer_; }

 protected:
  bool GetSizeImpl(uint32_t& width_out, uint32_t& height_out) const override;

 private:
  SDL_Window* window_ = nullptr;
  SDL_MetalView metal_view_ = nullptr;
  void* layer_ = nullptr;
};

}  // namespace ui
}  // namespace rex
