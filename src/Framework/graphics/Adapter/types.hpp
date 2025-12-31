#pragma once

#include <cstdint>
#include <vector>

#include "Base/Internal_Vector.hpp"


namespace graphic_framework::types{

using Vec3=Vector3;
using Vec2=Vector2;

// ============================================================================
// 颜色类型
// ============================================================================

struct Color
{
  float r, g, b, a;

  Color(float r = 1.0F, float g = 1.0F, float b = 1.0F, float a = 1.0F)
      : r(r), g(g), b(b), a(a)
  {
  }

  // 常用颜色常量
  static Color Red() { return {1.0F, 0.0F, 0.0F, 1.0F}; }
  static Color Green() { return {0.0F, 1.0F, 0.0F, 1.0F}; }
  static Color Blue() { return {0.0F, 0.0F, 1.0F, 1.0F}; }
  static Color White() { return {1.0F, 1.0F, 1.0F, 1.0F}; }
  static Color Black() { return {0.0F, 0.0F, 0.0F, 1.0F}; }
  static Color Yellow() { return {1.0F, 1.0F, 0.0F, 1.0F}; }
  static Color Magenta() { return {1.0F, 0.0F, 1.0F, 1.0F}; }
  static Color Cyan() { return {0.0F, 1.0F, 1.0F, 1.0F}; }
  static Color Gray() { return {0.5F, 0.5F, 0.5F, 1.0F}; }
  static Color Transparent() { return {0.0F, 0.0F, 0.0F, 0.0F}; }

  // 从8位RGB值创建
  static Color FromRGB(uint8_t r, uint8_t g, uint8_t b, uint8_t a = 255)
  {
    return {r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f};
  }
};

// ============================================================================
// 几何类型
// ============================================================================

struct Rectangle
{
  float x, y, width, height;

  Rectangle(float x = 0.0f, float y = 0.0f, float width = 0.0f,
            float height = 0.0f)
      : x(x), y(y), width(width), height(height)
  {
  }

  bool contains(float px, float py) const
  {
    return px >= x && px <= x + width && py >= y && py <= y + height;
  }
};

// ============================================================================
// 资源句柄系统
// ============================================================================

using std::uint8_t;
using std::uint16_t;
using std::uint32_t;



// 基础句柄类模板
template <typename T>
class Handle
{
private:
  uint32_t m_id;

public:
  Handle() : m_id(0) {}
  explicit Handle(uint32_t id) : m_id(id) {}

  [[nodiscard]] bool isValid() const { return m_id != 0; }
  [[nodiscard]] uint32_t id() const { return m_id; }

  bool operator==(const Handle& other) const { return m_id == other.m_id; }
  bool operator!=(const Handle& other) const { return m_id != other.m_id; }
  bool operator<(const Handle& other) const { return m_id < other.m_id; }

  // 用于哈希表
  struct Hash
  {
    std::size_t operator()(const Handle& handle) const
    {
      return std::hash<uint32_t>{}(handle.m_id);
    }
  };
};

// 具体资源类型
struct BufferType
{
};
struct TextureType
{
};
struct ShaderType
{
};
struct PipelineType
{
};

// 具体句柄类型
using BufferHandle = Handle<BufferType>;
using TextureHandle = Handle<TextureType>;
using ShaderHandle = Handle<ShaderType>;
using PipelineHandle = Handle<PipelineType>;

// ============================================================================
// 枚举类型定义
// ============================================================================

// 缓冲区用途
enum class BufferUsage {
  Vertex,   // 顶点缓冲区
  Index,    // 索引缓冲区
  Uniform,  // 统一缓冲区
  Storage   // 存储缓冲区
};

// 纹理格式
enum class TextureFormat {
  RGBA8,           // 8位RGBA
  RGB8,            // 8位RGB
  RGBA32F,         // 32位浮点RGBA
  Depth32,         // 32位深度
  Depth24Stencil8  // 24位深度+8位模板
};

// 着色器类型
enum class ShaderTypes {
  Vertex,    // 顶点着色器
  Fragment,  // 片段着色器
  Geometry,  // 几何着色器
  Compute    // 计算着色器
};

// 图元类型
enum class PrimitiveTypes {
  Points,        // 点
  Lines,         // 线
  LineStrip,     // 线带
  Triangles,     // 三角形
  TriangleStrip  // 三角带
};

// 混合模式
enum class BlendMode {
  None,      // 无混合
  Alpha,     // Alpha混合
  Additive,  // 加法混合
  Multiply   // 乘法混合
};

// ============================================================================
// 渲染命令结构
// ============================================================================

// 非索引绘制命令
struct DrawCommand
{
  uint32_t vertexCount;    // 顶点数量
  uint32_t instanceCount;  // 实例数量
  uint32_t firstVertex;    // 起始顶点
  uint32_t firstInstance;  // 起始实例

  DrawCommand(uint32_t vertices = 0, uint32_t instances = 1,
              uint32_t firstVert = 0, uint32_t firstInst = 0)
      : vertexCount(vertices),
        instanceCount(instances),
        firstVertex(firstVert),
        firstInstance(firstInst)
  {
  }
};

// 索引绘制命令
struct DrawIndexedCommand
{
  uint32_t indexCount;     // 索引数量
  uint32_t instanceCount;  // 实例数量
  uint32_t firstIndex;     // 起始索引
  int32_t vertexOffset;    // 顶点偏移
  uint32_t firstInstance;  // 起始实例

  DrawIndexedCommand(uint32_t indices = 0, uint32_t instances = 1,
                     uint32_t firstIdx = 0, int32_t vertOffset = 0,
                     uint32_t firstInst = 0)
      : indexCount(indices),
        instanceCount(instances),
        firstIndex(firstIdx),
        vertexOffset(vertOffset),
        firstInstance(firstInst)
  {
  }
};

// ============================================================================
// 顶点数据结构
// ============================================================================

// 基础顶点结构
struct Vertex
{
  Vec3 position;  // 位置
  Vec3 normal;    // 法线
  Vec2 texCoord;  // 纹理坐标
  Color color;    // 颜色

  Vertex() = default;
  Vertex(const Vec3& pos, const Vec3& norm = Vec3{0, 1, 0},
         const Vec2& uv = Vec2{0, 0}, const Color& col = Color::White())
      : position(pos), normal(norm), texCoord(uv), color(col)
  {
  }
};

// ============================================================================
// 批量操作数据结构
// ============================================================================

// 纹理绑定信息
struct TextureBinding
{
  TextureHandle handle;
  uint32_t slot;  // 纹理单元

  TextureBinding(TextureHandle tex = TextureHandle{}, uint32_t slot = 0)
      : handle(tex), slot(slot)
  {
  }
};

// 缓冲区绑定信息
struct BufferBinding
{
  BufferHandle handle;
  uint32_t target;  // 绑定目标 (GL_ARRAY_BUFFER等)
  uint32_t slot;    // 绑定槽位 (用于uniform buffer)

  BufferBinding(BufferHandle buf = BufferHandle{}, uint32_t tgt = 0,
                uint32_t slt = 0)
      : handle(buf), target(tgt), slot(slt)
  {
  }
};

// 批量资源绑定
struct ResourceBindings
{
  PipelineHandle pipeline;               // 绑定的管线
  std::vector<TextureBinding> textures;  // 绑定的纹理
  std::vector<BufferBinding> buffers;    // 绑定的缓冲区

  ResourceBindings() = default;

  // 添加纹理绑定
  void addTexture(TextureHandle texture, uint32_t slot)
  {
    textures.emplace_back(texture, slot);
  }

  // 添加缓冲区绑定
  void addBuffer(BufferHandle buffer, uint32_t target, uint32_t slot = 0)
  {
    buffers.emplace_back(buffer, target, slot);
  }

  // 设置管线
  void setPipeline(PipelineHandle pipelineHandle) { pipeline = pipelineHandle; }

  // 清空所有绑定
  void clear()
  {
    pipeline = PipelineHandle{};
    textures.clear();
    buffers.clear();
  }

  // 检查是否有绑定
  [[nodiscard]] bool isEmpty() const
  {
    return !pipeline.isValid() && textures.empty() && buffers.empty();
  }
};


// ============================================================================
// 渲染状态配置
// ============================================================================

// 视口配置
struct Viewport
{
  float x, y;           // 左下角位置
  float width, height;  // 尺寸
  float minDepth;       // 最小深度
  float maxDepth;       // 最大深度

  Viewport(float x = 0.0f, float y = 0.0f, float w = 0.0f, float h = 0.0f,
           float minD = 0.0f, float maxD = 1.0f)
      : x(x), y(y), width(w), height(h), minDepth(minD), maxDepth(maxD)
  {
  }
};

// 裁剪矩形
struct Scissor
{
  int32_t x, y;           // 左下角位置
  int32_t width, height;  // 尺寸

  Scissor(int32_t x = 0, int32_t y = 0, int32_t w = 0, int32_t h = 0)
      : x(x), y(y), width(w), height(h)
  {
  }
};

// 混合状态
struct BlendState
{
  bool enabled = false;
  BlendMode srcColor = BlendMode::None;
  BlendMode dstColor = BlendMode::None;
  BlendMode srcAlpha = BlendMode::None;
  BlendMode dstAlpha = BlendMode::None;
};

// 深度测试状态
struct DepthState
{
  bool testEnabled = true;
  bool writeEnabled = true;
  float nearPlane = 0.0F;
  float farPlane = 1.0F;
};

// ============================================================================
// 工具函数
// ============================================================================

// 计算对齐
inline constexpr size_t alignTo(size_t value, size_t alignment)
{
  return (value + alignment - 1) & ~(alignment - 1);
}

// 检查是否是小端序
inline bool isLittleEndian()
{
  union
  {
    uint32_t i;
    uint8_t c[4];
  } test = {0x01020304};
  return test.c[0] == 0x04;
}

// 类型安全的位操作
template <typename T>
constexpr T enumBit(T value)
{
  return static_cast<T>(1 << static_cast<int>(value));
}

template <typename T>
constexpr bool hasFlag(T flags, T flag)
{
  return (static_cast<int>(flags) & static_cast<int>(flag)) != 0;
}

}  // namespace graphic_framework::types