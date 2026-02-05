import { photoAccessHelper } from '@kit.MediaLibraryKit';
import { image } from '@kit.ImageKit';
import { BarcodeReader, Options, Result, Format, Binarizer, TextMode } from '@harmony-lib/zxing';
import { common2D } from '@kit.ArkGraphics2D';
import { fileIo } from '@kit.CoreFileKit';

interface formatToString {
  id: Format,
  name: string
}

@Entry
@Component
struct Index {
  @State message: string = 'ZXing-CPP 演示';
  @State resultText: string = '选择图片开始扫描';
  @State imagePixelMap: image.PixelMap | null = null;
  @State scanTime: string = '0';
  @State showSettings: boolean = false;
  @State isScanning: boolean = false;

  // 可配置参数
  @State selectedFormats: Set<Format> = new Set([Format.QR_CODE]);
  @State tryHarder: boolean = true;
  @State tryRotate: boolean = true;
  @State tryInvert: boolean = false;
  @State tryDownscale: boolean = true;
  @State tryDenoise: boolean = false;
  @State isPure: boolean = false;
  @State binarizer: Binarizer = Binarizer.LOCAL_AVERAGE;
  @State downscaleFactor: number = 3;
  @State downscaleThreshold: number = 500;

  private allFormats: Array<formatToString> = [
    { id: Format.QR_CODE, name: 'QR码' },
    { id: Format.EAN_13, name: 'EAN-13' },
    { id: Format.EAN_8, name: 'EAN-8' },
    { id: Format.CODE_128, name: 'Code128' },
    { id: Format.CODE_39, name: 'Code39' },
    { id: Format.DATA_MATRIX, name: 'DataMatrix' },
    { id: Format.PDF_417, name: 'PDF417' },
    { id: Format.AZTEC, name: 'Aztec' },
  ];

  getReader(): BarcodeReader {
    return new BarcodeReader(new Options(
      this.selectedFormats,
      this.tryHarder,
      this.tryRotate,
      this.tryInvert,
      this.tryDownscale,
      this.tryDenoise,
      this.isPure,
      this.binarizer,
      this.downscaleFactor,
      this.downscaleThreshold
    ));
  }

  async selectImage() {
    try {
      let photoSelectOptions = new photoAccessHelper.PhotoSelectOptions();
      photoSelectOptions.MIMEType = photoAccessHelper.PhotoViewMIMETypes.IMAGE_TYPE;
      photoSelectOptions.maxSelectNumber = 1;

      let photoPicker = new photoAccessHelper.PhotoViewPicker();
      let photoSelectResult = await photoPicker.select(photoSelectOptions);

      if (photoSelectResult && photoSelectResult.photoUris.length > 0) {
        await this.decodeImage(photoSelectResult.photoUris[0]);
      }
    } catch (err) {
      this.resultText = `选择失败: ${err.message}`;
    }
  }

  async decodeImage(uri: string) {
    this.isScanning = true;
    this.resultText = '正在扫描...';

    try {
      const file = fileIo.openSync(uri, fileIo.OpenMode.READ_ONLY);
      const filePath = getContext(this).cacheDir + '/' + file.name;
      fileIo.copyFileSync(file.fd, filePath);

      const imageSource = image.createImageSource(file.fd);
      this.imagePixelMap = await imageSource.createPixelMap();

      const reader = this.getReader();
      const results: Array<Result> = await reader.read(
        this.imagePixelMap,
        { left: 0, top: 0, right: 0, bottom: 0 } as common2D.Rect,
        0
      );

      this.scanTime = reader.lastReadTime.toString();

      if (results && results.length > 0) {
        let resultInfo = `🎉 成功识别 ${results.length} 个码\n`;
        resultInfo += `⏱️ 耗时: ${this.scanTime}ms\n\n`;

        results.forEach((result, index) => {
          resultInfo += `━━━━━ 结果 ${index + 1} ━━━━━\n`;
          resultInfo += `📊 格式: ${this.getFormatName(result.format)}\n`;
          resultInfo += `📝 内容: ${result.text || '(二进制)'}\n`;
          if (result.ecLevel) resultInfo += `🛡️ 纠错: ${result.ecLevel}\n`;
          resultInfo += `🔄 方向: ${result.orientation}°\n\n`;
        });

        this.resultText = resultInfo;
      } else {
        this.resultText = `❌ 未识别到码\n💡 提示: 尝试调整参数或更换图片`;
      }

      fileIo.closeSync(file.fd);
    } catch (err) {
      this.resultText = `⚠️ 解码失败\n${err.message}`;
      console.error(`解码失败: ${err.message}`);
    } finally {
      this.isScanning = false;
    }
  }

  getFormatName(format: number): string {
    const formats = ['NONE', 'AZTEC', 'CODABAR', 'CODE_39', 'CODE_93', 'CODE_128',
      'DATA_BAR', 'DATA_BAR_EXP', 'DATA_BAR_LTD', 'DATA_MATRIX', 'DX_FILM',
      'EAN_8', 'EAN_13', 'ITF', 'MAXICODE', 'PDF_417', 'QR_CODE',
      'MICRO_QR', 'RMQR', 'UPC_A', 'UPC_E'];
    return formats[format] || 'UNKNOWN';
  }

  toggleFormat(format: Format) {
    if (this.selectedFormats.has(format)) {
      this.selectedFormats.delete(format);
    } else {
      this.selectedFormats.add(format);
    }
    this.selectedFormats = new Set(this.selectedFormats);
  }

  @Builder settingsPanel() {
    Column() {
      // 格式选择
      Text('识别格式').fontSize(16).fontWeight(FontWeight.Bold).margin({ bottom: 10 })
      Flex({ wrap: FlexWrap.Wrap, justifyContent: FlexAlign.Start }) {
        ForEach(this.allFormats, (item: formatToString) => {
          Button(item.name)
            .fontSize(12)
            .padding({ left: 12, right: 12, top: 6, bottom: 6 })
            .margin({ right: 8, bottom: 8 })
            .backgroundColor(this.selectedFormats.has(item.id) ? '#007DFF' : '#F0F0F0')
            .fontColor(this.selectedFormats.has(item.id) ? Color.White : Color.Black)
            .onClick(() => this.toggleFormat(item.id))
        })
      }.margin({ bottom: 20 })

      // 优化选项
      Text('优化选项').fontSize(16).fontWeight(FontWeight.Bold).margin({ bottom: 10 })
      this.switchItem('增强识别 (tryHarder)', this.tryHarder, (val) => { this.tryHarder = val })
      this.switchItem('旋转识别 (tryRotate)', this.tryRotate, (val) => { this.tryRotate = val })
      this.switchItem('反色识别 (tryInvert)', this.tryInvert, (val) => { this.tryInvert = val })
      this.switchItem('缩小大图 (tryDownscale) ⭐', this.tryDownscale, (val) => { this.tryDownscale = val })
      this.switchItem('降噪处理 (tryDenoise)', this.tryDenoise, (val) => { this.tryDenoise = val })
      this.switchItem('纯净模式 (isPure)', this.isPure, (val) => { this.isPure = val })

      // 高级参数
      Text('高级参数').fontSize(16).fontWeight(FontWeight.Bold).margin({ top: 20, bottom: 10 })

      Row() {
        Text(`缩小倍数: ${this.downscaleFactor}`)
        Slider({ value: this.downscaleFactor, min: 2, max: 5, step: 1 })
          .layoutWeight(1)
          .margin({ left: 10 })
          .onChange((value) => { this.downscaleFactor = Math.round(value) })
      }.width('100%').margin({ bottom: 10 })

      Row() {
        Text(`缩小阈值: ${this.downscaleThreshold}`)
        Slider({ value: this.downscaleThreshold, min: 300, max: 1500, step: 100 })
          .layoutWeight(1)
          .margin({ left: 10 })
          .onChange((value) => { this.downscaleThreshold = Math.round(value) })
      }.width('100%')
    }
    .padding(20)
    .backgroundColor(Color.White)
  }

  @Builder switchItem(label: string, checked: boolean, onChange: (val: boolean) => void) {
    Row() {
      Text(label).fontSize(14).layoutWeight(1)
      Toggle({ type: ToggleType.Switch, isOn: checked })
        .onChange(onChange)
    }
    .width('100%')
    .height(40)
    .margin({ bottom: 5 })
  }

  build() {
    Column() {
      // 顶部标题栏
      Row() {
        Text(this.message)
          .fontSize(20)
          .fontWeight(FontWeight.Bold)
          .layoutWeight(1)

        Button('⚙️')
          .fontSize(18)
          .backgroundColor(this.showSettings ? '#007DFF' : '#F0F0F0')
          .fontColor(this.showSettings ? Color.White : Color.Black)
          .width(40)
          .height(40)
          .onClick(() => { this.showSettings = !this.showSettings })
      }
      .width('100%')
      .padding({ left: 20, right: 20, top: 20, bottom: 10 })

      if (this.showSettings) {
        Scroll() {
          this.settingsPanel()
        }
        .height('40%')
        .scrollBar(BarState.Auto)
        .backgroundColor('#FAFAFA')
      }

      Scroll() {
        Column() {
          // 图片预览
          if (this.imagePixelMap) {
            Image(this.imagePixelMap)
              .width('100%')
              .height(200)
              .objectFit(ImageFit.Contain)
              .borderRadius(8)
              .margin({ bottom: 15 })
          } else {
            Column() {
              Text('📷').fontSize(50).margin({ bottom: 10 })
              Text('选择图片').fontSize(14).fontColor('#999')
            }
            .width('100%')
            .height(200)
            .justifyContent(FlexAlign.Center)
            .border({ width: 2, color: '#E0E0E0', style: BorderStyle.Dashed })
            .borderRadius(8)
            .margin({ bottom: 15 })
          }

          // 结果显示
          Column() {
            Row() {
              Text('扫描结果').fontSize(16).fontWeight(FontWeight.Bold).layoutWeight(1)
              if (this.scanTime !== '0') {
                Text(`⏱️ ${this.scanTime}ms`)
                  .fontSize(12)
                  .fontColor('#666')
              }
            }.width('100%').margin({ bottom: 10 })

            Text(this.resultText)
              .fontSize(13)
              .width('100%')
              .padding(15)
              .backgroundColor('#F5F5F5')
              .borderRadius(8)
              .fontColor(this.isScanning ? '#007DFF' : '#333')
          }
          .padding(20)
          .backgroundColor(Color.White)
          .borderRadius(12)
          .margin({ bottom: 15 })

          // 操作按钮
          Button('选择图片扫描')
            .width('100%')
            .height(50)
            .fontSize(16)
            .enabled(!this.isScanning)
            .opacity(this.isScanning ? 0.5 : 1)
            .onClick(() => { this.selectImage() })
            .margin({ bottom: 10 })

          Button('清除')
            .width('100%')
            .height(50)
            .fontSize(16)
            .backgroundColor('#F56C6C')
            .enabled(!this.isScanning)
            .opacity(this.isScanning ? 0.5 : 1)
            .onClick(() => {
              this.imagePixelMap = null;
              this.resultText = '选择图片开始扫描';
              this.scanTime = '0';
            })

          // 底部提示
          Text('💡 提示：点击右上角⚙️调整参数')
            .fontSize(12)
            .fontColor('#999')
            .margin({ top: 15 })
        }
        .padding(20)
      }
      .layoutWeight(1)
    }
    .width('100%')
    .height('100%')
    .backgroundColor('#F8F9FA')
  }
}
