#pragma once

#include "types.hpp"

namespace aurora::gfx {
inline constexpr bool UseTextureBuffer = true;
inline constexpr uint64_t UniformBufferSize = 25165824; // 24 MiB
inline constexpr uint64_t VertexBufferSize = 33554432;  // 32 MiB: 8 split-screen views drew up to 15 MB
inline constexpr uint64_t IndexBufferSize = 16777216;   // 16 MiB: 8 views, up to 7 MB
// 40 MiB: 8 views, up to 22 MB. DeviceStorageSize must stay within WebGPU's default 128 MiB storage binding.
inline constexpr uint64_t StorageBufferSize = 41943040;
inline constexpr uint64_t DeviceStorageSize = 3 * StorageBufferSize;
inline constexpr uint64_t TextureUploadSize = 25165824; // 24 MiB

namespace detail {
constexpr uint32_t next_storage_base(uint32_t base, uint32_t staged, uint32_t alignment) noexcept {
  const uint32_t next = AURORA_ALIGN(base + staged, alignment);
  return next + StorageBufferSize <= DeviceStorageSize ? next : 0;
}

struct Resources {
  wgpu::Buffer vertexBuffer;
  wgpu::Buffer uniformBuffer;
  wgpu::Buffer indexBuffer;
  wgpu::Buffer storageBuffer;
  wgpu::BindGroupLayout staticBindGroupLayout;
  wgpu::BindGroup staticBindGroup;
  wgpu::BindGroupLayout uniformBindGroupLayout;
  wgpu::BindGroup uniformBindGroup;
  wgpu::Limits limits;
  AuroraStats stats{};
};

Resources& resources() noexcept;
} // namespace detail
} // namespace aurora::gfx
