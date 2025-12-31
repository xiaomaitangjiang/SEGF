/*#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>

#include <unordered_map>
#include <vector>
#include "adapter.hpp"

namespace graphic_framework::adapter::SDLadapter {
// SDL 资源句柄定义
struct SDLBufferHandle
{
  GLuint vbo;
  GLuint size;
};

struct SDLTextureHandle
{
  GLuint textureId;
  int width, height;
};

struct SDLShaderHandle
{
  GLuint shaderId;
  ShaderTypes type;
};

struct SDLPipelineHandle
{
  GLuint programId;
  std::vector<GLenum> attributes;
};

// SDL 特定的 OpenGL 上下文管理
class GLContextManager
{
public:
  static GLContextManager& instance()
  {
    static GLContextManager manager;
    return manager;
  }

  bool initialize(SDL_Window* window)
  {
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK,
                        SDL_GL_CONTEXT_PROFILE_CORE);

    glContext = SDL_GL_CreateContext(window);
    if (!glContext) {
      SDL_Log("Failed to create OpenGL context: %s", SDL_GetError());
      return false;
    }

// 初始化 GLEW（如果需要）
#ifdef USE_GLEW
    glewExperimental = GL_TRUE;
    if (glewInit() != GLEW_OK) {
      SDL_Log("Failed to initialize GLEW");
      return false;
    }
#endif

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    return true;
  }

  void destroy()
  {
    if (glContext) {
      SDL_GL_DeleteContext(glContext);
      glContext = nullptr;
    }
  }

  SDL_GLContext getContext() const { return glContext; }

private:
  SDL_GLContext glContext = nullptr;
};

using graphic_framework::adapter::IAdapter;

    // SDLAdapter 实现类
    class SDLAdapter : public IAdapter<SDLAdapter>
{
public:
  SDLAdapter() = default;
  ~SDLAdapter() { cleanup(); }

  // 初始化 SDL 和 OpenGL
  bool initialize(const std::string& title, int width, int height)
  {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
      SDL_Log("SDL initialization failed: %s", SDL_GetError());
      return false;
    }

    // 创建窗口
    window = SDL_CreateWindow(title.c_str(), SDL_WINDOWPOS_CENTERED,
                              SDL_WINDOWPOS_CENTERED, width, height,
                              SDL_WINDOW_OPENGL | SDL_WINDOW_SHOWN);

    if (!window) {
      SDL_Log("Window creation failed: %s", SDL_GetError());
      return false;
    }

    // 初始化 OpenGL 上下文
    if (!GLContextManager::instance().initialize(window)) {
      return false;
    }

    // 设置默认状态
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glViewport(0, 0, width, height);

    // 初始化资源池
    initializeDefaultResources();

    return true;
  }

  // 资源管理实现
  BufferHandle createBufferImpl(const void* data, size_t size,
                                BufferUsage usage)
  {
    /*
    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);

    GLenum glUsage;
    switch (usage) {
      case BufferUsage::Static:
        glUsage = GL_STATIC_DRAW;
        break;
      case BufferUsage::Dynamic:
        glUsage = GL_DYNAMIC_DRAW;
        break;
      case BufferUsage::Stream:
        glUsage = GL_STREAM_DRAW;
        break;
      default:
        glUsage = GL_STATIC_DRAW;
        break;
    }

    glBufferData(GL_ARRAY_BUFFER, size, data, glUsage);
    glBindBuffer(GL_ARRAY_BUFFER, 0);

    SDLBufferHandle handle;
    handle.vbo = vbo;
    handle.size = static_cast<GLuint>(size);

    bufferPool[vbo] = handle;
    return BufferHandle{reinterpret_cast<uint64_t>(vbo)};
  }

  TextureHandle createTextureImpl(uint32_t width, uint32_t height,
                                  TextureFormat format)
  {
    GLuint textureId;
    glGenTextures(1, &textureId);
    glBindTexture(GL_TEXTURE_2D, textureId);

    // 设置纹理参数
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    // 根据格式分配纹理内存
    GLenum internalFormat, dataFormat, dataType;
    getGLTextureFormat(format, internalFormat, dataFormat, dataType);

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, width, height, 0, dataFormat,
                 dataType, nullptr);

    glBindTexture(GL_TEXTURE_2D, 0);

    SDLTextureHandle handle;
    handle.textureId = textureId;
    handle.width = width;
    handle.height = height;

    texturePool[textureId] = handle;
    return TextureHandle{static_cast<uint32_t>(static_cast<uint64_t>(textureId))};
  }

  ShaderHandle createShaderImpl(const std::string& source, ShaderTypes type)
  {
    GLenum glShaderType;
    switch (type) {
      case ShaderTypes::Vertex:
        glShaderType = GL_VERTEX_SHADER;
        break;
      case ShaderTypes::Fragment:
        glShaderType = GL_FRAGMENT_SHADER;
        break;
      case ShaderTypes::Geometry:
        glShaderType = GL_GEOMETRY_SHADER;
        break;
      default:
        return ShaderHandle{0};
    }

    GLuint shaderId = glCreateShader(glShaderType);
    const char* sourceStr = source.c_str();
    glShaderSource(shaderId, 1, &sourceStr, nullptr);
    glCompileShader(shaderId);

    // 检查编译错误
    GLint success;
    glGetShaderiv(shaderId, GL_COMPILE_STATUS, &success);
    if (!success) {
      char infoLog[512];
      glGetShaderInfoLog(shaderId, 512, nullptr, infoLog);
      SDL_Log("Shader compilation failed: %s", infoLog);
      glDeleteShader(shaderId);
      return ShaderHandle{0};
    }

    SDLShaderHandle handle;
    handle.shaderId = shaderId;
    handle.type = type;

    shaderPool[shaderId] = handle;
    return ShaderHandle{reinterpret_cast<uint64_t>(shaderId)};
  }

  PipelineHandle createPipelineImpl(const ShaderHandle& vertexShader,
                                    const ShaderHandle& fragmentShader)
  {
    // 获取实际的 SDL 资源
    GLuint vertId = static_cast<GLuint>(vertexShader.id);
    GLuint fragId = static_cast<GLuint>(fragmentShader.id);

    if (shaderPool.find(vertId) == shaderPool.end() ||
        shaderPool.find(fragId) == shaderPool.end()) {
      return PipelineHandle{0};
    }

    // 创建程序
    GLuint programId = glCreateProgram();
    glAttachShader(programId, vertId);
    glAttachShader(programId, fragId);
    glLinkProgram(programId);

    // 检查链接错误
    GLint success;
    glGetProgramiv(programId, GL_LINK_STATUS, &success);
    if (!success) {
      char infoLog[512];
      glGetProgramInfoLog(programId, 512, nullptr, infoLog);
      SDL_Log("Program linking failed: %s", infoLog);
      glDeleteProgram(programId);
      return PipelineHandle{0};
    }

    SDLPipelineHandle handle;
    handle.programId = programId;

    // 查询属性信息
    GLint numAttributes;
    glGetProgramiv(programId, GL_ACTIVE_ATTRIBUTES, &numAttributes);

    pipelinePool[programId] = handle;
    return PipelineHandle{reinterpret_cast<uint64_t>(programId)};
  }

  void destroyBufferImpl(BufferHandle handle)
  {
    GLuint vbo = static_cast<GLuint>(handle.id);
    if (bufferPool.find(vbo) != bufferPool.end()) {
      glDeleteBuffers(1, &vbo);
      bufferPool.erase(vbo);
    }
  }

  void destroyTextureImpl(TextureHandle handle)
  {
    GLuint texId = static_cast<GLuint>(handle.id);
    if (texturePool.find(texId) != texturePool.end()) {
      glDeleteTextures(1, &texId);
      texturePool.erase(texId);
    }
  }

  void destroyShaderImpl(ShaderHandle handle)
  {
    GLuint shaderId = static_cast<GLuint>(handle.id);
    if (shaderPool.find(shaderId) != shaderPool.end()) {
      glDeleteShader(shaderId);
      shaderPool.erase(shaderId);
    }
  }

  void destroyPipelineImpl(PipelineHandle handle)
  {
    GLuint programId = static_cast<GLuint>(handle.id);
    if (pipelinePool.find(programId) != pipelinePool.end()) {
      glDeleteProgram(programId);
      pipelinePool.erase(programId);
    }
  }

  void updateBufferImpl(BufferHandle handle, const void* data, size_t size)
  {
    GLuint vbo = static_cast<GLuint>(handle.id);
    if (bufferPool.find(vbo) != bufferPool.end()) {
      glBindBuffer(GL_ARRAY_BUFFER, vbo);
      glBufferSubData(GL_ARRAY_BUFFER, 0, size, data);
      glBindBuffer(GL_ARRAY_BUFFER, 0);
    }
  }

  // 渲染命令实现
  void beginFrameImpl()
  {
    // 清空帧缓冲区
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // 重置渲染状态
    currentPipeline = 0;
    currentVertexBuffer = 0;

    // 可以在这里开始计时或收集性能数据
    frameStartTime = SDL_GetTicks();
  }

  void endFrameImpl()
  {
    // 交换缓冲区
    SDL_GL_SwapWindow(window);

    // 限制帧率（可选）
    Uint32 frameTime = SDL_GetTicks() - frameStartTime;
    if (frameTime < targetFrameTime) {
      SDL_Delay(targetFrameTime - frameTime);
    }
  }

  void setClearColorImpl(const Color& color)
  {
    glClearColor(color.r, color.g, color.b, color.a);
  }

  void clearImpl() { glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); }

  void bindPipelineImpl(PipelineHandle pipeline)
  {
    GLuint programId = static_cast<GLuint>(pipeline.id);
    if (pipelinePool.find(programId) != pipelinePool.end()) {
      glUseProgram(programId);
      currentPipeline = programId;
    }
  }

  void bindVertexBufferImpl(BufferHandle buffer)
  {
    GLuint vbo = static_cast<GLuint>(buffer.id);
    if (bufferPool.find(vbo) != bufferPool.end()) {
      glBindBuffer(GL_ARRAY_BUFFER, vbo);
      currentVertexBuffer = vbo;
    }
  }

  void drawImpl(const DrawCommand& command)
  {
    if (currentPipeline == 0) return;

    // 设置顶点属性
    setupVertexAttributes();

    // 执行绘制
    GLenum mode = getGLDrawMode(command.mode);
    glDrawArrays(mode, command.first, command.count);

    // 重置状态
    resetVertexAttributes();
  }

  // 批量操作实现
  void bindResourcesImpl(const ResourceBindings& bindings)
  {
    // 绑定纹理
    for (const auto& textureBinding : bindings.textures) {
      GLuint unit = textureBinding.unit;
      GLuint textureId = static_cast<GLuint>(textureBinding.texture.id);

      if (texturePool.find(textureId) != texturePool.end()) {
        glActiveTexture(GL_TEXTURE0 + unit);
        glBindTexture(GL_TEXTURE_2D, textureId);
      }
    }

    // 绑定统一缓冲区
    for (const auto& uboBinding : bindings.uniformBuffers) {
      GLuint bindingPoint = uboBinding.binding;
      GLuint uboId = static_cast<GLuint>(uboBinding.buffer.id);

      if (bufferPool.find(uboId) != bufferPool.end()) {
        glBindBufferBase(GL_UNIFORM_BUFFER, bindingPoint, uboId);
      }
    }
  }

  void drawMultipleImpl(uint32_t count, const DrawCommand* commands)
  {
    if (currentPipeline == 0) return;

    setupVertexAttributes();

    for (uint32_t i = 0; i < count; ++i) {
      const DrawCommand& cmd = commands[i];

      // 可以在这里设置每个绘制命令的特殊状态
      if (cmd.scissorEnabled) {
        glEnable(GL_SCISSOR_TEST);
        glScissor(cmd.scissorRect.x, cmd.scissorRect.y, cmd.scissorRect.width,
                  cmd.scissorRect.height);
      }

      GLenum mode = getGLDrawMode(cmd.mode);
      glDrawArrays(mode, cmd.first, cmd.count);

      if (cmd.scissorEnabled) {
        glDisable(GL_SCISSOR_TEST);
      }
    }

    resetVertexAttributes();
  }

  // SDL 特定方法
  bool pollEvents()
  {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_QUIT) {
        return false;
      }
      // 处理其他事件...
    }
    return true;
  }

  void getWindowSize(int& width, int& height) const
  {
    SDL_GetWindowSize(window, &width, &height);
  }

private:
  SDL_Window* window = nullptr;
  Uint32 frameStartTime = 0;
  const Uint32 targetFrameTime = 1000 / 60;  // 60 FPS

  // 当前状态
  GLuint currentPipeline = 0;
  GLuint currentVertexBuffer = 0;

  // 资源池
  std::unordered_map<GLuint, SDLBufferHandle> bufferPool;
  std::unordered_map<GLuint, SDLTextureHandle> texturePool;
  std::unordered_map<GLuint, SDLShaderHandle> shaderPool;
  std::unordered_map<GLuint, SDLPipelineHandle> pipelinePool;

  void cleanup()
  {
    // 清理所有资源
    for (auto& pair : pipelinePool) {
      glDeleteProgram(pair.first);
    }
    for (auto& pair : shaderPool) {
      glDeleteShader(pair.first);
    }
    for (auto& pair : texturePool) {
      glDeleteTextures(1, &pair.first);
    }
    for (auto& pair : bufferPool) {
      glDeleteBuffers(1, &pair.first);
    }

    GLContextManager::instance().destroy();

    if (window) {
      SDL_DestroyWindow(window);
      window = nullptr;
    }

    SDL_Quit();
  }

  void getGLTextureFormat(TextureFormat format, GLenum& internalFormat,
                          GLenum& dataFormat, GLenum& dataType)
  {
    switch (format) {
      case TextureFormat::RGBA8:
        internalFormat = GL_RGBA8;
        dataFormat = GL_RGBA;
        dataType = GL_UNSIGNED_BYTE;
        break;
      case TextureFormat::RGB8:
        internalFormat = GL_RGB8;
        dataFormat = GL_RGB;
        dataType = GL_UNSIGNED_BYTE;
        break;
      case TextureFormat::RGBA32F:
        internalFormat = GL_RGBA32F;
        dataFormat = GL_RGBA;
        dataType = GL_FLOAT;
        break;
      default:
        internalFormat = GL_RGBA8;
        dataFormat = GL_RGBA;
        dataType = GL_UNSIGNED_BYTE;
        break;
    }
  }

  GLenum getGLDrawMode(DrawMode mode)
  {
    switch (mode) {
      case DrawMode::Points:
        return GL_POINTS;
      case DrawMode::Lines:
        return GL_LINES;
      case DrawMode::LineStrip:
        return GL_LINE_STRIP;
      case DrawMode::Triangles:
        return GL_TRIANGLES;
      case DrawMode::TriangleStrip:
        return GL_TRIANGLE_STRIP;
      default:
        return GL_TRIANGLES;
    }
  }

  void setupVertexAttributes()
  {
    if (currentPipeline == 0 || currentVertexBuffer == 0) return;

    auto it = pipelinePool.find(currentPipeline);
    if (it == pipelinePool.end()) return;

    // 这里可以根据 pipeline 的 attributes 配置来设置顶点属性
    // 简化版：设置位置属性
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8,
                          (void*)0);

    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 8,
                          (void*)(sizeof(float) * 3));

    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 8,
                          (void*)(sizeof(float) * 6));
  }

  void resetVertexAttributes()
  {
    glDisableVertexAttribArray(0);
    glDisableVertexAttribArray(1);
    glDisableVertexAttribArray(2);
  }

  void initializeDefaultResources()
  {
    // 创建默认着色器
    const char* defaultVertexShader = R"(
            #version 330 core
            layout(location = 0) in vec3 position;
            layout(location = 1) in vec3 color;
            layout(location = 2) in vec2 texCoord;
            
            out vec3 fragColor;
            out vec2 fragTexCoord;
            
            uniform mat4 model;
            uniform mat4 view;
            uniform mat4 projection;
            
            void main() {
                gl_Position = projection * view * model * vec4(position, 1.0);
                fragColor = color;
                fragTexCoord = texCoord;
            }
        )";

    const char* defaultFragmentShader = R"(
            #version 330 core
            in vec3 fragColor;
            in vec2 fragTexCoord;
            
            out vec4 outColor;
            
            uniform sampler2D texSampler;
            
            void main() {
                outColor = texture(texSampler, fragTexCoord) * vec4(fragColor, 1.0);
            }
        )";

    auto vertShader =
        createShaderImpl(defaultVertexShader, ShaderTypes::Vertex);
    auto fragShader =
        createShaderImpl(defaultFragmentShader, ShaderTypes::Fragment);
    defaultPipeline = createPipelineImpl(vertShader, fragShader);
  }

  PipelineHandle defaultPipeline{0};
};
*/