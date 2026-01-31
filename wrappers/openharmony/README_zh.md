# ZXing-CPP OpenHarmony

[![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-OpenHarmony-orange.svg)]()
[![API](https://img.shields.io/badge/API-12+-brightgreen.svg)]()

基于 [ZXing-CPP](https://github.com/zxing-cpp/zxing-cpp) 的 OpenHarmony/HarmonyOS 原生扩展库，支持快速高效的条形码和二维码识别。

[English](README_en.md) | 简体中文

## ✨ 特性

- 🚀 **高性能识别** - 基于 C++ 原生实现，识别速度快
- 📱 **多格式支持** - 支持 QR码、EAN、Code128、DataMatrix、PDF417 等 20+ 种码制
- 🔄 **异步处理** - 支持异步识别，不阻塞主线程
- 🎯 **智能优化** - 自动缩放大图、旋转识别、反色处理等多种优化策略
- 🛠️ **灵活配置** - 丰富的参数配置，满足各种场景需求
- 💪 **类型安全** - 完整的 TypeScript 类型定义
- 📦 **轻量级** - 无额外依赖，包体积小

## 📦 安装

### 使用 ohpm

```bash
ohpm install @harmony-lib/zxing
```

### 手动安装

1. 下载本仓库
2. 将 `wrappers/openharmony/zxingcpp` 目录复制到你的项目 `oh_modules` 目录
3. 在 `oh-package.json5` 中添加依赖：

```json5
{
  "dependencies": {
    "@harmony-lib/zxing": "file:./oh_modules/zxingcpp"
  }
}
```

## 🚀 快速开始

### 基础用法

```typescript
import { BarcodeReader, Options, Format } from '@harmony-lib/zxing';
import { image } from '@kit.ImageKit';

// 创建读取器（使用默认配置）
const reader = new BarcodeReader();

// 从 PixelMap 读取条码
const pixelMap: image.PixelMap = ...; // 你的图片
const results = await reader.read(pixelMap);

// 处理结果
if (results.length > 0) {
  console.log('识别内容:', results[0].text);
  console.log('格式:', results[0].format);
}
```

### 自定义配置

```typescript
import { BarcodeReader, Options, Format, Binarizer } from '@harmony-lib/zxing';

// 创建自定义选项
const options = new Options(
  new Set([Format.QR_CODE, Format.EAN_13]), // 只识别 QR码 和 EAN-13
  true,   // tryHarder - 增强识别
  true,   // tryRotate - 旋转识别
  false,  // tryInvert - 反色识别
  true,   // tryDownscale - 缩小大图（重要！）
  false,  // tryDenoise - 降噪
  false,  // isPure - 纯净模式
  Binarizer.LOCAL_AVERAGE, // 二值化算法
  3,      // downscaleFactor - 缩小倍数
  500     // downscaleThreshold - 缩小阈值
);

const reader = new BarcodeReader(options);
const results = await reader.read(pixelMap);
```

### 区域识别

```typescript
import { common2D } from '@kit.ArkGraphics2D';

// 只识别图片中间区域
const roi: common2D.Rect = {
  left: 100,
  top: 100,
  right: 500,
  bottom: 500
};

const results = await reader.read(pixelMap, roi, 0);
```

### 同步识别（不推荐）

```typescript
// 同步模式会阻塞主线程，仅适用于小图片
const results = reader.readSync(pixelMap);
```

## 📚 API 文档

### BarcodeReader

条形码/二维码读取器类。

#### 构造函数

```typescript
constructor(options?: Options)
```

创建一个 BarcodeReader 实例。

**参数:**
- `options` (可选) - 识别选项配置，默认使用最佳实践配置

**示例:**
```typescript
const reader = new BarcodeReader(); // 默认配置
const customReader = new BarcodeReader(options); // 自定义配置
```

#### 方法

##### read (异步)

```typescript
async read(
  pixelMap: image.PixelMap,
  roi?: common2D.Rect,
  orientation?: number
): Promise<Array<Result>>
```

异步识别图片中的条码（**推荐使用**）。

**参数:**
- `pixelMap` - 要识别的图片
- `roi` (可选) - 识别区域，默认全图
- `orientation` (可选) - 图片方向（0/90/180/270），默认 0

**返回:**
- `Promise<Array<Result>>` - 识别结果数组

**示例:**
```typescript
// 全图识别
const results = await reader.read(pixelMap);

// 区域识别
const results = await reader.read(pixelMap, {
  left: 0, top: 0, right: 1000, bottom: 1000
});

// 指定方向
const results = await reader.read(pixelMap, undefined, 90);
```

##### readSync (同步)

```typescript
readSync(
  pixelMap: image.PixelMap,
  roi?: common2D.Rect,
  orientation?: number
): Array<Result>
```

同步识别图片中的条码（会阻塞主线程，不推荐用于大图）。

**参数:** 同 `read` 方法

**返回:**
- `Array<Result>` - 识别结果数组

#### 属性

##### lastReadTime

```typescript
readonly lastReadTime: number
```

最后一次识别耗时（毫秒）。

**示例:**
```typescript
await reader.read(pixelMap);
console.log(`识别耗时: ${reader.lastReadTime}ms`);
```

---

### Options

识别选项配置类。

#### 构造函数

```typescript
constructor(
  formats?: Set<Format>,
  tryHarder?: boolean,
  tryRotate?: boolean,
  tryInvert?: boolean,
  tryDownscale?: boolean,
  tryDenoise?: boolean,
  isPure?: boolean,
  binarizer?: Binarizer,
  downscaleFactor?: number,
  downscaleThreshold?: number,
  minLineCount?: number,
  maxNumberOfSymbols?: number,
  tryCode39ExtendedMode?: boolean,
  validateCode39CheckSum?: boolean,
  validateITFCheckSum?: boolean,
  returnCodabarStartEnd?: boolean,
  returnErrors?: boolean,
  eanAddOnSymbol?: EanAddOnSymbol,
  textMode?: TextMode,
  characterSet?: string
)
```

**参数详解:**

| 参数 | 类型 | 默认值 | 说明 |
|------|------|--------|------|
| `formats` | `Set<Format>` | 全部格式 | 要识别的码制集合 |
| `tryHarder` | `boolean` | `true` | 增强识别模式，提高准确率但耗时更长 |
| `tryRotate` | `boolean` | `true` | 尝试旋转图片识别（90°/180°/270°） |
| `tryInvert` | `boolean` | `false` | 尝试反色识别（白底黑码 ↔ 黑底白码） |
| `tryDownscale` | `boolean` | `true` | 自动缩小大图 ⭐**重要** |
| `tryDenoise` | `boolean` | `false` | 降噪处理 |
| `isPure` | `boolean` | `false` | 纯净模式（图片只含一个码且无干扰） |
| `binarizer` | `Binarizer` | `LOCAL_AVERAGE` | 二值化算法 |
| `downscaleFactor` | `number` | `3` | 缩小倍数（2-5） |
| `downscaleThreshold` | `number` | `500` | 缩小阈值（像素） |
| `minLineCount` | `number` | `2` | 最小扫描线数 |
| `maxNumberOfSymbols` | `number` | `255` | 最大识别码数 |

**示例:**
```typescript
// 快速模式 - 只识别 QR码
const fastOptions = new Options(
  new Set([Format.QR_CODE]),
  false, // tryHarder
  false, // tryRotate
  false, // tryInvert
  true,  // tryDownscale（保留）
);

// 高精度模式 - 识别所有格式
const accurateOptions = new Options(
  undefined, // 所有格式
  true,      // tryHarder
  true,      // tryRotate
  true,      // tryInvert
  true,      // tryDownscale
  true,      // tryDenoise
);
```

---

### Result

识别结果对象。

#### 属性

```typescript
interface Result {
  format: Format;           // 码制格式
  text: string;             // 识别内容（UTF-8）
  bytes: Uint8Array;        // 原始字节数据
  ecLevel: string;          // 纠错级别（QR码）
  contentType: ContentType; // 内容类型
  position: Position;       // 码在图片中的位置
  orientation: number;      // 方向角度（度）
  isMirrored: boolean;      // 是否镜像
  isInverted: boolean;      // 是否反色
  lineCount: number;        // 扫描线数
}
```

#### Position（位置信息）

```typescript
interface Position {
  topLeft: Point;
  topRight: Point;
  bottomLeft: Point;
  bottomRight: Point;
}

interface Point {
  x: number;
  y: number;
}
```

**示例:**
```typescript
const results = await reader.read(pixelMap);
results.forEach(result => {
  console.log('格式:', result.format);
  console.log('内容:', result.text);
  console.log('位置:', result.position.topLeft);
  console.log('方向:', result.orientation, '度');
});
```

---

### Format (枚举)

支持的码制格式。

```typescript
enum Format {
  NONE = 0,
  AZTEC = 1,
  CODABAR = 2,
  CODE_39 = 3,
  CODE_93 = 4,
  CODE_128 = 5,
  DATA_BAR = 6,
  DATA_BAR_EXPANDED = 7,
  DATA_BAR_LIMITED = 8,
  DATA_MATRIX = 9,
  DX_FILM_EDGE = 10,
  EAN_8 = 11,
  EAN_13 = 12,
  ITF = 13,
  MAXICODE = 14,
  PDF_417 = 15,
  QR_CODE = 16,        // QR码（最常用）
  MICRO_QR_CODE = 17,
  RMQR_CODE = 18,
  UPC_A = 19,
  UPC_E = 20,
}
```

---

### Binarizer (枚举)

二值化算法。

```typescript
enum Binarizer {
  LOCAL_AVERAGE = 0,  // 局部平均（推荐，适用于大多数场景）
  GLOBAL_HISTOGRAM = 1, // 全局直方图（适用于高对比度图片）
  FIXED_THRESHOLD = 2,  // 固定阈值（调试用）
  BOOL_CAST = 3,        // 布尔转换（调试用）
}
```

---

### TextMode (枚举)

文本编码模式。

```typescript
enum TextMode {
  PLAIN = 0,      // 纯文本
  ECI = 1,        // ECI 编码
  HRI = 2,        // 人类可读解释
  HEX = 3,        // 十六进制
  ESCAPED = 4,    // 转义字符
}
```

## 🎯 使用场景与最佳实践

### 场景一：扫描支付码（QR码）

**推荐配置:**
```typescript
const options = new Options(
  new Set([Format.QR_CODE]),
  true,   // tryHarder
  true,   // tryRotate
  false,  // tryInvert
  true,   // tryDownscale - 必须开启！
  false,  // tryDenoise
  false,  // isPure
  Binarizer.LOCAL_AVERAGE,
  3,      // downscaleFactor
  500     // downscaleThreshold
);
```

**为什么 tryDownscale 必须开启？**

现代手机拍摄的照片分辨率很高（如 3072×4096），ZXing-CPP 内部使用固定的 256×256 采样网格。对于大图，这意味着：
- 原图 3072×4096：采样步长约 16 像素，容易**漏掉**小码
- 缩小后 1024×1365：采样步长约 5 像素，能准确捕捉

**识别时间:** 1000-3000ms

---

### 场景二：扫描商品条形码（EAN/UPC）

**推荐配置:**
```typescript
const options = new Options(
  new Set([Format.EAN_13, Format.EAN_8, Format.UPC_A]),
  true,   // tryHarder
  false,  // tryRotate（条形码不需要）
  false,  // tryInvert
  true,   // tryDownscale
  false,  // tryDenoise
  false,  // isPure
);
```

**识别时间:** 500-1500ms

---

### 场景三：扫描物流单号（Code128）

**推荐配置:**
```typescript
const options = new Options(
  new Set([Format.CODE_128, Format.CODE_39]),
  true,   // tryHarder
  true,   // tryRotate
  true,   // tryInvert（快递单可能有反色）
  true,   // tryDownscale
  true,   // tryDenoise（快递单可能有污损）
);
```

**识别时间:** 1500-3000ms

---

### 场景四：批量识别（性能优先）

**推荐配置:**
```typescript
const options = new Options(
  new Set([Format.QR_CODE]),
  false,  // tryHarder - 关闭
  false,  // tryRotate - 关闭
  false,  // tryInvert - 关闭
  true,   // tryDownscale - 保留
  false,  // tryDenoise - 关闭
  true,   // isPure - 开启（假设图片质量好）
);
```

**识别时间:** 200-800ms

---

### 场景五：高精度识别（准确率优先）

**推荐配置:**
```typescript
const options = new Options(
  undefined, // 所有格式
  true,      // tryHarder
  true,      // tryRotate
  true,      // tryInvert
  true,      // tryDownscale
  true,      // tryDenoise
  false,     // isPure
);
```

**识别时间:** 3000-8000ms

## 📂 项目结构

```
zxing-cpp-openharmony/
├── core/                          # ZXing-CPP 核心库
│   └── src/                       # C++ 源码
├── wrappers/
│   └── openharmony/               # OpenHarmony 封装
│       ├── zxingcpp/              # 原生模块
│       │   ├── src/main/cpp/      # C++ N-API 桥接代码
│       │   │   ├── ZXingCpp.cpp   # 主要实现
│       │   │   └── types/         # TypeScript 类型定义
│       │   ├── Index.ets          # ArkTS 导出
│       │   └── oh-package.json5   # 模块配置
│       └── entry/                 # 示例应用
│           └── src/main/ets/pages/
│               └── Index.ets      # Demo UI
├── CMakeLists.txt                 # 根构建配置
└── README_zh.md                   # 本文档
```

## 🔧 高级用法

### 1. 内存管理

```typescript
// BarcodeReader 会自动管理内存
const reader = new BarcodeReader();
const results = await reader.read(pixelMap);

// PixelMap 使用完后需要手动释放
pixelMap.release();
```

### 2. 错误处理

```typescript
try {
  const results = await reader.read(pixelMap);
  if (results.length === 0) {
    console.warn('未识别到码');
    // 尝试调整参数或提示用户重新拍照
  }
} catch (error) {
  console.error('识别失败:', error.message);
  // 检查 PixelMap 是否有效
  // 检查图片格式是否支持
}
```

### 3. 性能优化

```typescript
// ❌ 不推荐：每次都创建新实例
async function scan(pixelMap: image.PixelMap) {
  const reader = new BarcodeReader(); // 重复创建
  return await reader.read(pixelMap);
}

// ✅ 推荐：复用实例
class ScanService {
  private reader = new BarcodeReader();
  
  async scan(pixelMap: image.PixelMap) {
    return await this.reader.read(pixelMap);
  }
}
```

### 4. 多线程识别

```typescript
// N-API 已自动在 Worker 线程执行，无需手动处理
// 调用 read() 方法不会阻塞主线程
const results = await reader.read(largePixelMap); // 自动在后台执行
```

### 5. 调试日志

```typescript
// 检查识别耗时
const results = await reader.read(pixelMap);
console.log(`识别耗时: ${reader.lastReadTime}ms`);
console.log(`识别到 ${results.length} 个码`);

// 查看详细信息
results.forEach((result, index) => {
  console.log(`结果 ${index + 1}:`, {
    format: result.format,
    text: result.text,
    orientation: result.orientation,
    lineCount: result.lineCount,
    isInverted: result.isInverted,
  });
});
```

## 🤝 贡献指南

欢迎贡献代码、报告问题或提出建议！

### 贡献流程

1. **Fork 本仓库**
2. **创建特性分支** (`git checkout -b feature/AmazingFeature`)
3. **提交更改** (`git commit -m 'Add some AmazingFeature'`)
4. **推送到分支** (`git push origin feature/AmazingFeature`)
5. **提交 Pull Request**

### 开发指南

#### 环境要求

- DevEco Studio 5.0+
- OpenHarmony SDK API 12+
- CMake 3.16+
- Node.js 16+ (用于 ohpm)

#### 构建项目

```bash
# 安装依赖
ohpm install

# 构建 C++ 库
cd wrappers/openharmony/zxingcpp
# DevEco Studio 会自动触发 CMake 构建

# 运行示例应用
# 在 DevEco Studio 中打开 entry 模块并运行
```

#### 测试

```typescript
// 添加单元测试到 entry/src/test/ets/
import { describe, it, expect } from '@ohos/hypium';
import { BarcodeReader, Format } from '@harmony-lib/zxing';

describe('BarcodeReader', () => {
  it('should read QR code', async () => {
    const reader = new BarcodeReader();
    const pixelMap = ...; // 测试图片
    const results = await reader.read(pixelMap);
    expect(results.length).toBeGreaterThan(0);
  });
});
```

#### 代码规范

- **C++**: 遵循 [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)
- **ArkTS/TypeScript**: 遵循 [OpenHarmony 代码规范](https://gitee.com/openharmony/docs/blob/master/zh-cn/contribute/OpenHarmony-coding-style-guide.md)
- 提交前运行 `clang-format` 格式化 C++ 代码

### 报告问题

提交 Issue 时请包含：
- 问题描述
- 复现步骤
- 预期行为
- 实际行为
- 测试图片（如果可能）
- 设备信息（型号、系统版本、API Level）

## 📄 开源协议

本项目采用 [Apache License 2.0](LICENSE) 协议开源。

**核心依赖:**
- [ZXing-CPP](https://github.com/zxing-cpp/zxing-cpp) - Apache License 2.0

## 🙏 致谢

- [ZXing-CPP](https://github.com/zxing-cpp/zxing-cpp) 项目及其贡献者
- OpenHarmony 社区

## 📮 联系方式

- **Issues**: [GitHub Issues](https://github.com/yourusername/zxing-cpp-openharmony/issues)
- **Discussions**: [GitHub Discussions](https://github.com/yourusername/zxing-cpp-openharmony/discussions)

---

**⭐ 如果觉得有用，请给个 Star！**
