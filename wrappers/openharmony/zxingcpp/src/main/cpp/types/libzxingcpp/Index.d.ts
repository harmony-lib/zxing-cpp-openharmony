import { image } from "@kit.ImageKit";
import { Options, Result } from '../../../ets/BarcodeReader'

export const readBitmap: (bitmap: image.PixelMap, left: number, top: number, width: number, height: number, rotation: number, options: Options)  => { time: number, res: Array<Result> };
