#pragma once

#include<string>
#include"../util.hpp"
#include"types.hpp"



namespace graphic_framework::adapter{


using types::BufferHandle;
using types::TextureHandle;
using types::ShaderHandle;
using types::PipelineHandle;

using types::BufferUsage;
using types::TextureFormat;
using types::ShaderTypes;
using types::DrawCommand;
using types::ResourceBindings;
using types::Color;

template <typename Impl>
class IAdapter
{
private:
  Impl& impl() { return static_cast<Impl&>(*this); }
  const Impl& impl() const { return static_cast<const Impl&>(*this); }

public:
  // 资源管理 - 直接内联委托
  FORCE_INLINE BufferHandle createBuffer(const void* data, size_t size,
                                          BufferUsage usage)
  {
    return impl().createBufferImpl(data, size, usage);
  }

  FORCE_INLINE TextureHandle createTexture(uint32_t width, uint32_t height,
                                            TextureFormat format)
  {
    return impl().createTextureImpl(width, height, format);
  }

  FORCE_INLINE ShaderHandle createShader(const std::string& source,
                                          ShaderTypes type)
  {
    return impl().createShaderImpl(source, type);
  }

  FORCE_INLINE PipelineHandle createPipeline(
      const ShaderHandle& vertexShader, const ShaderHandle& fragmentShader)
  {
    return impl().createPipelineImpl(vertexShader, fragmentShader);
  }

  FORCE_INLINE void destroyBuffer(BufferHandle handle)
  {
    impl().destroyBufferImpl(handle);
  }

  FORCE_INLINE void destroyTexture(TextureHandle handle)
  {
    impl().destroyTextureImpl(handle);
  }

  FORCE_INLINE void destroyShader(ShaderHandle handle)
  {
    impl().destroyShaderImpl(handle);
  }

  FORCE_INLINE void destroyPipeline(PipelineHandle handle)
  {
    impl().destroyPipelineImpl(handle);
  }

  FORCE_INLINE void updateBuffer(BufferHandle handle, const void* data,
                                  size_t size)
  {
    impl().updateBufferImpl(handle, data, size);
  }

  // 渲染命令
  FORCE_INLINE void beginFrame() { impl().beginFrameImpl(); }

  FORCE_INLINE void endFrame() { impl().endFrameImpl(); }

  FORCE_INLINE void setClearColor(const Color& color)
  {
    impl().setClearColorImpl(color);
  }

  FORCE_INLINE void clear() { impl().clearImpl(); }

  FORCE_INLINE void bindPipeline(PipelineHandle pipeline)
  {
    impl().bindPipelineImpl(pipeline);
  }

  FORCE_INLINE void bindVertexBuffer(BufferHandle buffer)
  {
    impl().bindVertexBufferImpl(buffer);
  }

  FORCE_INLINE void draw(const DrawCommand& command)
  {
    impl().drawImpl(command);
  }

  // 批量操作
  FORCE_INLINE void bindResources(const ResourceBindings& bindings)
  {
    impl().bindResourcesImpl(bindings);
  }

  FORCE_INLINE void drawMultiple(uint32_t count, const DrawCommand* commands)
  {
    impl().drawMultipleImpl(count, commands);
  }
};

} // namespace graphic_framework::adapter




