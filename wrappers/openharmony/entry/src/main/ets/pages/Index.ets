import { photoAccessHelper } from '@kit.MediaLibraryKit';
import { image } from '@kit.ImageKit';
import { BarcodeReader, Options, Result, Format } from '@harmony-lib/zxing';
import { common2D } from '@kit.ArkGraphics2D';
import { fileIo } from '@kit.CoreFileKit';

@Entry
@Component
struct Index {
  @State message: string = 'ZXing-CPP 二维码/条形码扫描测试';
  @State resultText: string = '点击下方按钮选择图片进行扫描';
  @State imagePixelMap: image.PixelMap | null = null;
  // 创建Options并指定要识别的格式（QR码、常见条形码等）
  // 启用优化选项以加速大图处理
  private reader: BarcodeReader = new BarcodeReader(new Options(
    new Set([Format.QR_CODE]),
    true,  // tryHarder
    true,  // tryRotate
    false, // tryInvert
    true,  // tryDownscale - 重要！自动缩小大图
    false, // tryDenoise
    false  // isPure
  ));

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
      this.resultText = `选择图片失败: ${err.message}`;
    }
  }

  async decodeImage(uri: string) {
    try {
      // copy到沙箱
      // 以只读模式打开指定的文件，通过传入的uri参数确定要打开的文件位置
      const file = fileIo.openSync(uri, fileIo.OpenMode.READ_ONLY)
      // 构建一个新的文件路径，存储拷贝后的文件
      const filePath = getContext(this).cacheDir + '/' + file.name
      // 将打开的文件同步的复制到新构建的文件路径
      fileIo.copyFileSync(file.fd, filePath)
      // 创建ImageSource
      const imageSource = image.createImageSource(file.fd);
      // 获取PixelMap
      this.imagePixelMap = await imageSource.createPixelMap();

      // 使用BarcodeReader扫描
      const startTime = Date.now();
      const results: Array<Result> = this.reader.readSync(
        this.imagePixelMap,
        { left: 0, top: 0, right: 0, bottom: 0 } as common2D.Rect,
        0
      );
      const endTime = Date.now();

      // 显示结果
      if (results && results.length > 0) {
        let resultInfo = `✅ 扫描成功！\n\n`;
        resultInfo += `识别到 ${results.length} 个码\n`;
        resultInfo += `耗时: ${this.reader.lastReadTime}ms\n\n`;

        results.forEach((result, index) => {
          resultInfo += `--- 结果 ${index + 1} ---\n`;
          resultInfo += `格式: ${this.getFormatName(result.format)}\n`;
          resultInfo += `内容: ${result.text || '(二进制数据)'}\n`;
          if (result.ecLevel) {
            resultInfo += `纠错级别: ${result.ecLevel}\n`;
          }
          resultInfo += `方向: ${result.orientation}°\n`;
          resultInfo += `\n`;
        });

        this.resultText = resultInfo;
      } else {
        this.resultText = `❌ 未识别到任何条形码或二维码\n请尝试其他图片`;
      }
      fileIo.closeSync(file.fd)
    } catch (err) {
      this.resultText = `解码失败: ${err.message}`;
      console.log(`解码失败: ${err.message}`)
    }
  }

  getFormatName(format: number): string {
    const formats = ['NONE', 'AZTEC', 'CODABAR', 'CODE_39', 'CODE_93', 'CODE_128',
                     'DATA_BAR', 'DATA_BAR_EXPANDED', 'DATA_BAR_LIMITED', 'DATA_MATRIX',
                     'DX_FILM_EDGE', 'EAN_8', 'EAN_13', 'ITF', 'MAXICODE', 'PDF_417',
                     'QR_CODE', 'MICRO_QR_CODE', 'RMQR_CODE', 'UPC_A', 'UPC_E'];
    return formats[format] || 'UNKNOWN';
  }

  build() {
    Column() {
      // 标题
      Text(this.message)
        .fontSize(20)
        .fontWeight(FontWeight.Bold)
        .margin({ top: 20, bottom: 20 })

      // 图片预览区域
      if (this.imagePixelMap) {
        Image(this.imagePixelMap)
          .width('90%')
          .height(300)
          .objectFit(ImageFit.Contain)
          .border({ width: 1, color: '#CCCCCC' })
          .borderRadius(8)
          .margin({ bottom: 20 })
      } else {
        Column() {
          Text('📷')
            .fontSize(60)
          Text('未选择图片')
            .fontSize(14)
            .fontColor('#999999')
            .margin({ top: 10 })
        }
        .width('90%')
        .height(300)
        .justifyContent(FlexAlign.Center)
        .border({ width: 1, color: '#CCCCCC', style: BorderStyle.Dashed })
        .borderRadius(8)
        .margin({ bottom: 20 })
      }

      // 结果显示区域
      Scroll() {
        Text(this.resultText)
          .fontSize(14)
          .padding(15)
          .width('90%')
          .backgroundColor('#F5F5F5')
          .borderRadius(8)
      }
      .width('100%')
      .height(200)
      .margin({ bottom: 20 })

      // 选择图片按钮
      Button('选择图片扫描')
        .width('90%')
        .height(50)
        .fontSize(16)
        .onClick(() => {
          this.selectImage();
        })
        .margin({ bottom: 10 })

      // 清除按钮
      Button('清除')
        .width('90%')
        .height(50)
        .fontSize(16)
        .backgroundColor('#FF6B6B')
        .onClick(() => {
          this.imagePixelMap = null;
          this.resultText = '点击下方按钮选择图片进行扫描';
        })
    }
    .width('100%')
    .height('100%')
    .padding(20)
  }
}
