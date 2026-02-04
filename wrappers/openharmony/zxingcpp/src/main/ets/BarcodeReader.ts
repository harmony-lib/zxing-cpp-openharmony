/*
 * Copyright (c) 2026-present zxing-cpp-openharmony
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     http://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 */

import { common2D } from '@kit.ArkGraphics2D';
import { image } from '@kit.ImageKit';
import { readBitmap, readBitmapSync } from 'libzxingcpp.so';

export enum Format{
  NONE, AZTEC, CODABAR, CODE_39, CODE_93, CODE_128, DATA_BAR, DATA_BAR_EXPANDED, DATA_BAR_LIMITED,
  DATA_MATRIX, DX_FILM_EDGE, EAN_8, EAN_13, ITF, MAXICODE, PDF_417, QR_CODE, MICRO_QR_CODE, RMQR_CODE, UPC_A, UPC_E
}

export enum ContentType {
  TEXT, BINARY, MIXED, GS1, ISO15434, UNKNOWN_ECI
}

export enum Binarizer {
  LOCAL_AVERAGE, GLOBAL_HISTOGRAM, FIXED_THRESHOLD, BOOL_CAST
}

export enum EanAddOnSymbol {
  IGNORE, READ, REQUIRE
}

export enum TextMode {
  PLAIN, ECI, HRI, HEX, ESCAPED
}

export enum ErrorType {
  FORMAT, CHECKSUM, UNSUPPORTED
}

export class Options {
  formats: Array<Format>
  tryHarder: boolean
  tryRotate: boolean
  tryInvert: boolean
  tryDownscale: boolean
  tryDenoise: boolean
  isPure: boolean
  binarizer: Binarizer
  downscaleFactor: number
  downscaleThreshold: number
  minLineCount: number
  maxNumberOfSymbols: number
  tryCode39ExtendedMode: boolean
  returnErrors: boolean
  eanAddOnSymbol: EanAddOnSymbol
  textMode: TextMode
  constructor(
    formats: Set<Format> = new Set<Format>(),
    tryHarder: boolean = false,
    tryRotate: boolean = false,
    tryInvert: boolean = false,
    tryDownscale: boolean = false,
    tryDenoise: boolean = false,
    isPure: boolean = false,
    binarizer: Binarizer = Binarizer.LOCAL_AVERAGE,
    downscaleFactor: number = 3,
    downscaleThreshold: number = 50,
    minLineCount: number = 2,
    maxNumberOfSymbols: number = 0xff,
    tryCode39ExtendedMode: boolean = true,
    returnErrors: boolean = false,
    eanAddOnSymbol: EanAddOnSymbol = EanAddOnSymbol.IGNORE,
    textMode: TextMode = TextMode.HRI
  ) {
    this.formats = Array.from(formats)
    this.tryHarder = tryHarder
    this.tryRotate = tryRotate
    this.tryInvert = tryInvert
    this.tryDownscale = tryDownscale
    this.tryDenoise = tryDenoise
    this.isPure = isPure
    this.binarizer = binarizer
    this.downscaleFactor = downscaleFactor
    this.downscaleThreshold = downscaleThreshold
    this.minLineCount = minLineCount
    this.maxNumberOfSymbols = maxNumberOfSymbols
    this.tryCode39ExtendedMode = tryCode39ExtendedMode
    this.returnErrors = returnErrors
    this.eanAddOnSymbol = eanAddOnSymbol
    this.textMode = textMode
  }
}

export interface ZxingError {
  type: ErrorType;
  message: string;
}

export interface Position {
  topLeft: common2D.Point,
  topRight: common2D.Point,
  bottomRight: common2D.Point,
  bottomLeft: common2D.Point,
  orientation: number
}

export interface Result {
  format: Format,
  bytes?: ArrayBuffer,
  text?: string,
  contentType: ContentType,
  position: Position,
  orientation: number,
  ecLevel?: string,
  symbologyIdentifier?: string,
  sequenceSize: number,
  sequenceIndex: number,
  sequenceId?: string,
  readerInit: boolean,
  lineCount: number,
  error?: ZxingError,
}

export class BarcodeReader {
  options: Options
  constructor(options: Options = new Options()) {
    this.options = options
  }
  public lastReadTime : number = 0 // runtime of last read call in ms (for debugging purposes only)

  public async read(bitmap: image.PixelMap, cropRect: common2D.Rect = {left: 0, top: 0, right: 0, bottom: 0}, rotation: number = 0): Promise<Array<Result>> {
    let result = await readBitmap(bitmap, cropRect.left, cropRect.top, cropRect.right - cropRect.left, cropRect.bottom - cropRect.top, rotation, this.options)
    this.lastReadTime = result.time
    return result.res
  }

  public readSync(bitmap: image.PixelMap, cropRect: common2D.Rect = {left: 0, top: 0, right: 0, bottom: 0}, rotation: number = 0): Array<Result> {
    let result = readBitmapSync(bitmap, cropRect.left, cropRect.top, cropRect.right - cropRect.left, cropRect.bottom - cropRect.top, rotation, this.options)
    this.lastReadTime = result.time
    return result.res
  }
}
