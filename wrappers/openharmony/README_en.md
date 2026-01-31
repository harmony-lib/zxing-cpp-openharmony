# ZXing-CPP OpenHarmony

[![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)
[![Platform](https://img.shields.io/badge/platform-OpenHarmony-orange.svg)]()
[![API](https://img.shields.io/badge/API-12+-brightgreen.svg)]()

OpenHarmony/HarmonyOS native wrapper for [ZXing-CPP](https://github.com/zxing-cpp/zxing-cpp), providing fast and efficient barcode and QR code recognition.

English | [简体中文](README_zh.md)

## ✨ Features

- 🚀 **High Performance** - Native C++ implementation for fast recognition
- 📱 **Multi-Format Support** - Supports 20+ formats including QR, EAN, Code128, DataMatrix, PDF417
- 🔄 **Async Processing** - Async recognition without blocking main thread
- 🎯 **Smart Optimization** - Auto downscaling, rotation, inversion and more
- 🛠️ **Flexible Configuration** - Rich parameter options for various scenarios
- 💪 **Type Safe** - Complete TypeScript type definitions
- 📦 **Lightweight** - No additional dependencies, small package size

## 📦 Installation

### Using ohpm

```bash
ohpm install @harmony-lib/zxing
```

### Manual Installation

1. Clone this repository
2. Copy `wrappers/openharmony/zxingcpp` to your project's `oh_modules` directory
3. Add dependency in `oh-package.json5`:

```json5
{
  "dependencies": {
    "@harmony-lib/zxing": "file:./oh_modules/zxingcpp"
  }
}
```

## 🚀 Quick Start

### Basic Usage

```typescript
import { BarcodeReader, Options, Format } from '@harmony-lib/zxing';
import { image } from '@kit.ImageKit';

// Create reader with default config
const reader = new BarcodeReader();

// Read barcodes from PixelMap
const pixelMap: image.PixelMap = ...; // Your image
const results = await reader.read(pixelMap);

// Process results
if (results.length > 0) {
  console.log('Text:', results[0].text);
  console.log('Format:', results[0].format);
}
```

### Custom Configuration

```typescript
import { BarcodeReader, Options, Format, Binarizer } from '@harmony-lib/zxing';

// Create custom options
const options = new Options(
  new Set([Format.QR_CODE, Format.EAN_13]), // Only QR and EAN-13
  true,   // tryHarder - enhance recognition
  true,   // tryRotate - try rotation
  false,  // tryInvert - try inversion
  true,   // tryDownscale - downscale large images (IMPORTANT!)
  false,  // tryDenoise - denoise
  false,  // isPure - pure mode
  Binarizer.LOCAL_AVERAGE, // binarization algorithm
  3,      // downscaleFactor - downscale factor
  500     // downscaleThreshold - downscale threshold
);

const reader = new BarcodeReader(options);
const results = await reader.read(pixelMap);
```

### Region of Interest

```typescript
import { common2D } from '@kit.ArkGraphics2D';

// Only scan center region
const roi: common2D.Rect = {
  left: 100,
  top: 100,
  right: 500,
  bottom: 500
};

const results = await reader.read(pixelMap, roi, 0);
```

### Synchronous Read (Not Recommended)

```typescript
// Sync mode blocks main thread, only use for small images
const results = reader.readSync(pixelMap);
```

## 📚 API Documentation

### BarcodeReader

Barcode/QR code reader class.

#### Constructor

```typescript
constructor(options?: Options)
```

Creates a BarcodeReader instance.

**Parameters:**
- `options` (optional) - Recognition options, defaults to best practice config

**Example:**
```typescript
const reader = new BarcodeReader(); // Default config
const customReader = new BarcodeReader(options); // Custom config
```

#### Methods

##### read (Async)

```typescript
async read(
  pixelMap: image.PixelMap,
  roi?: common2D.Rect,
  orientation?: number
): Promise<Array<Result>>
```

Asynchronously reads barcodes from image (**Recommended**).

**Parameters:**
- `pixelMap` - Image to scan
- `roi` (optional) - Region of interest, defaults to full image
- `orientation` (optional) - Image orientation (0/90/180/270), defaults to 0

**Returns:**
- `Promise<Array<Result>>` - Array of recognition results

**Example:**
```typescript
// Full image scan
const results = await reader.read(pixelMap);

// Region scan
const results = await reader.read(pixelMap, {
  left: 0, top: 0, right: 1000, bottom: 1000
});

// With orientation
const results = await reader.read(pixelMap, undefined, 90);
```

##### readSync (Sync)

```typescript
readSync(
  pixelMap: image.PixelMap,
  roi?: common2D.Rect,
  orientation?: number
): Array<Result>
```

Synchronously reads barcodes (blocks main thread, not recommended for large images).

**Parameters:** Same as `read` method

**Returns:**
- `Array<Result>` - Array of recognition results

#### Properties

##### lastReadTime

```typescript
readonly lastReadTime: number
```

Last recognition duration in milliseconds.

**Example:**
```typescript
await reader.read(pixelMap);
console.log(`Scan time: ${reader.lastReadTime}ms`);
```

---

### Options

Recognition options configuration class.

#### Constructor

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

**Parameters:**

| Parameter | Type | Default | Description |
|-----------|------|---------|-------------|
| `formats` | `Set<Format>` | All formats | Set of formats to recognize |
| `tryHarder` | `boolean` | `true` | Enhanced mode, better accuracy but slower |
| `tryRotate` | `boolean` | `true` | Try rotation (90°/180°/270°) |
| `tryInvert` | `boolean` | `false` | Try inversion (white on black ↔ black on white) |
| `tryDownscale` | `boolean` | `true` | Auto downscale large images ⭐**IMPORTANT** |
| `tryDenoise` | `boolean` | `false` | Denoise processing |
| `isPure` | `boolean` | `false` | Pure mode (single code, no interference) |
| `binarizer` | `Binarizer` | `LOCAL_AVERAGE` | Binarization algorithm |
| `downscaleFactor` | `number` | `3` | Downscale factor (2-5) |
| `downscaleThreshold` | `number` | `500` | Downscale threshold (pixels) |
| `minLineCount` | `number` | `2` | Minimum scan lines |
| `maxNumberOfSymbols` | `number` | `255` | Maximum symbols to detect |

**Example:**
```typescript
// Fast mode - QR only
const fastOptions = new Options(
  new Set([Format.QR_CODE]),
  false, // tryHarder
  false, // tryRotate
  false, // tryInvert
  true,  // tryDownscale (keep it)
);

// Accurate mode - all formats
const accurateOptions = new Options(
  undefined, // All formats
  true,      // tryHarder
  true,      // tryRotate
  true,      // tryInvert
  true,      // tryDownscale
  true,      // tryDenoise
);
```

---

### Result

Recognition result object.

#### Properties

```typescript
interface Result {
  format: Format;           // Barcode format
  text: string;             // Decoded text (UTF-8)
  bytes: Uint8Array;        // Raw byte data
  ecLevel: string;          // Error correction level (QR)
  contentType: ContentType; // Content type
  position: Position;       // Position in image
  orientation: number;      // Orientation angle (degrees)
  isMirrored: boolean;      // Is mirrored
  isInverted: boolean;      // Is inverted
  lineCount: number;        // Number of scan lines
}
```

#### Position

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

**Example:**
```typescript
const results = await reader.read(pixelMap);
results.forEach(result => {
  console.log('Format:', result.format);
  console.log('Text:', result.text);
  console.log('Position:', result.position.topLeft);
  console.log('Orientation:', result.orientation, 'degrees');
});
```

---

### Format (Enum)

Supported barcode formats.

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
  QR_CODE = 16,        // QR Code (most common)
  MICRO_QR_CODE = 17,
  RMQR_CODE = 18,
  UPC_A = 19,
  UPC_E = 20,
}
```

---

### Binarizer (Enum)

Binarization algorithms.

```typescript
enum Binarizer {
  LOCAL_AVERAGE = 0,  // Local average (recommended for most cases)
  GLOBAL_HISTOGRAM = 1, // Global histogram (for high contrast images)
  FIXED_THRESHOLD = 2,  // Fixed threshold (for debugging)
  BOOL_CAST = 3,        // Boolean cast (for debugging)
}
```

---

### TextMode (Enum)

Text encoding modes.

```typescript
enum TextMode {
  PLAIN = 0,      // Plain text
  ECI = 1,        // ECI encoding
  HRI = 2,        // Human Readable Interpretation
  HEX = 3,        // Hexadecimal
  ESCAPED = 4,    // Escaped characters
}
```

## 🎯 Use Cases & Best Practices

### Case 1: Scanning Payment QR Codes

**Recommended Config:**
```typescript
const options = new Options(
  new Set([Format.QR_CODE]),
  true,   // tryHarder
  true,   // tryRotate
  false,  // tryInvert
  true,   // tryDownscale - MUST enable!
  false,  // tryDenoise
  false,  // isPure
  Binarizer.LOCAL_AVERAGE,
  3,      // downscaleFactor
  500     // downscaleThreshold
);
```

**Why tryDownscale is Essential?**

Modern phone cameras capture high-resolution photos (e.g., 3072×4096). ZXing-CPP uses a fixed 256×256 sampling grid internally. For large images:
- Original 3072×4096: ~16px sampling step, **misses** small codes
- Downscaled 1024×1365: ~5px sampling step, captures accurately

**Recognition Time:** 1000-3000ms

---

### Case 2: Scanning Product Barcodes (EAN/UPC)

**Recommended Config:**
```typescript
const options = new Options(
  new Set([Format.EAN_13, Format.EAN_8, Format.UPC_A]),
  true,   // tryHarder
  false,  // tryRotate (not needed for barcodes)
  false,  // tryInvert
  true,   // tryDownscale
  false,  // tryDenoise
  false,  // isPure
);
```

**Recognition Time:** 500-1500ms

---

### Case 3: Scanning Shipping Labels (Code128)

**Recommended Config:**
```typescript
const options = new Options(
  new Set([Format.CODE_128, Format.CODE_39]),
  true,   // tryHarder
  true,   // tryRotate
  true,   // tryInvert (labels may have inverted colors)
  true,   // tryDownscale
  true,   // tryDenoise (labels may be damaged)
);
```

**Recognition Time:** 1500-3000ms

---

### Case 4: Batch Scanning (Performance Priority)

**Recommended Config:**
```typescript
const options = new Options(
  new Set([Format.QR_CODE]),
  false,  // tryHarder - disable
  false,  // tryRotate - disable
  false,  // tryInvert - disable
  true,   // tryDownscale - keep
  false,  // tryDenoise - disable
  true,   // isPure - enable (assume good quality)
);
```

**Recognition Time:** 200-800ms

---

### Case 5: High Accuracy (Accuracy Priority)

**Recommended Config:**
```typescript
const options = new Options(
  undefined, // All formats
  true,      // tryHarder
  true,      // tryRotate
  true,      // tryInvert
  true,      // tryDownscale
  true,      // tryDenoise
  false,     // isPure
);
```

**Recognition Time:** 3000-8000ms

## 📂 Project Structure

```
zxing-cpp-openharmony/
├── core/                          # ZXing-CPP core library
│   └── src/                       # C++ source code
├── wrappers/
│   └── openharmony/               # OpenHarmony wrapper
│       ├── zxingcpp/              # Native module
│       │   ├── src/main/cpp/      # C++ N-API bridge
│       │   │   ├── ZXingCpp.cpp   # Main implementation
│       │   │   └── types/         # TypeScript definitions
│       │   ├── Index.ets          # ArkTS exports
│       │   └── oh-package.json5   # Module config
│       └── entry/                 # Example app
│           └── src/main/ets/pages/
│               └── Index.ets      # Demo UI
├── CMakeLists.txt                 # Root build config
└── README_en.md                   # This file
```

## 🔧 Advanced Usage

### 1. Memory Management

```typescript
// BarcodeReader manages memory automatically
const reader = new BarcodeReader();
const results = await reader.read(pixelMap);

// PixelMap must be released manually after use
pixelMap.release();
```

### 2. Error Handling

```typescript
try {
  const results = await reader.read(pixelMap);
  if (results.length === 0) {
    console.warn('No barcodes found');
    // Try adjusting parameters or ask user to retake photo
  }
} catch (error) {
  console.error('Recognition failed:', error.message);
  // Check if PixelMap is valid
  // Check if image format is supported
}
```

### 3. Performance Optimization

```typescript
// ❌ Bad: Creating new instance every time
async function scan(pixelMap: image.PixelMap) {
  const reader = new BarcodeReader(); // Repeated creation
  return await reader.read(pixelMap);
}

// ✅ Good: Reuse instance
class ScanService {
  private reader = new BarcodeReader();
  
  async scan(pixelMap: image.PixelMap) {
    return await this.reader.read(pixelMap);
  }
}
```

### 4. Multi-threading

```typescript
// N-API automatically executes on worker thread
// Calling read() won't block main thread
const results = await reader.read(largePixelMap); // Auto background execution
```

### 5. Debug Logging

```typescript
// Check recognition time
const results = await reader.read(pixelMap);
console.log(`Scan time: ${reader.lastReadTime}ms`);
console.log(`Found ${results.length} codes`);

// View details
results.forEach((result, index) => {
  console.log(`Result ${index + 1}:`, {
    format: result.format,
    text: result.text,
    orientation: result.orientation,
    lineCount: result.lineCount,
    isInverted: result.isInverted,
  });
});
```

## 🤝 Contributing

Contributions, issues and feature requests are welcome!

### Contribution Workflow

1. **Fork the repository**
2. **Create feature branch** (`git checkout -b feature/AmazingFeature`)
3. **Commit changes** (`git commit -m 'Add some AmazingFeature'`)
4. **Push to branch** (`git push origin feature/AmazingFeature`)
5. **Submit Pull Request**

### Development Guide

#### Requirements

- DevEco Studio 5.0+
- OpenHarmony SDK API 12+
- CMake 3.16+
- Node.js 16+ (for ohpm)

#### Build

```bash
# Install dependencies
ohpm install

# Build C++ library
cd wrappers/openharmony/zxingcpp
# DevEco Studio will trigger CMake build automatically

# Run example app
# Open entry module in DevEco Studio and run
```

#### Testing

```typescript
// Add unit tests to entry/src/test/ets/
import { describe, it, expect } from '@ohos/hypium';
import { BarcodeReader, Format } from '@harmony-lib/zxing';

describe('BarcodeReader', () => {
  it('should read QR code', async () => {
    const reader = new BarcodeReader();
    const pixelMap = ...; // Test image
    const results = await reader.read(pixelMap);
    expect(results.length).toBeGreaterThan(0);
  });
});
```

#### Code Style

- **C++**: Follow [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html)
- **ArkTS/TypeScript**: Follow [OpenHarmony Code Style](https://gitee.com/openharmony/docs/blob/master/zh-cn/contribute/OpenHarmony-coding-style-guide.md)
- Run `clang-format` before committing C++ code

### Reporting Issues

When submitting an issue, please include:
- Description
- Steps to reproduce
- Expected behavior
- Actual behavior
- Test image (if possible)
- Device info (model, OS version, API level)

## 📄 License

This project is licensed under [Apache License 2.0](LICENSE).

**Core Dependencies:**
- [ZXing-CPP](https://github.com/zxing-cpp/zxing-cpp) - Apache License 2.0

## 🙏 Acknowledgements

- [ZXing-CPP](https://github.com/zxing-cpp/zxing-cpp) project and contributors
- OpenHarmony community

## 📮 Contact

- **Issues**: [GitHub Issues](https://github.com/yourusername/zxing-cpp-openharmony/issues)
- **Discussions**: [GitHub Discussions](https://github.com/yourusername/zxing-cpp-openharmony/discussions)

---

**⭐ Star us if you find it helpful!**
