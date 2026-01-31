#include "napi/native_api.h"


#include "ReadBarcode.h"

#include <cstdint>
#include <cstring>
#include <map>
#include <multimedia/image_framework/image/pixelmap_native.h>
#include <hilog/log.h>
#include <chrono>
#include <exception>
#include <stdexcept>
#include <string>
#include <string_view>

using namespace ZXing;
using namespace std::string_literals;

//#define PACKAGE "zxingcpp/BarcodeReader$"

#define ZX_LOG_TAG "zxingcpp"
#define LOGV(...) OH_LOG_Print(LOG_APP, LOG_INFO, LOG_DOMAIN, ZX_LOG_TAG, __VA_ARGS__)
#define LOGD(...) OH_LOG_Print(LOG_APP, LOG_DEBUG, LOG_DOMAIN, ZX_LOG_TAG, __VA_ARGS__)
#define LOGW(...) OH_LOG_Print(LOG_APP, LOG_WARN, LOG_DOMAIN, ZX_LOG_TAG, __VA_ARGS__)
#define LOGE(...) OH_LOG_Print(LOG_APP, LOG_ERROR, LOG_DOMAIN, ZX_LOG_TAG, __VA_ARGS__)


static BarcodeFormat ArktsToBarcodeFormat(int format)
{
	// These have to be the names of the enum constants in the arkts code.
	switch (format) {
    case 0: return BarcodeFormat::None;
	case 1: return BarcodeFormat::Aztec;
	case 2: return BarcodeFormat::Codabar;
	case 3: return BarcodeFormat::Code39;
	case 4: return BarcodeFormat::Code93;
	case 5: return BarcodeFormat::Code128;
	case 6: return BarcodeFormat::DataBar;
	case 7: return BarcodeFormat::DataBarExp;
	case 8: return BarcodeFormat::DataBarLtd;
	case 9: return BarcodeFormat::DataMatrix;
	case 10: return BarcodeFormat::DXFilmEdge;
	case 11: return BarcodeFormat::EAN8;
	case 12: return BarcodeFormat::EAN13;
	case 13: return BarcodeFormat::ITF;
	case 14: return BarcodeFormat::MaxiCode;
	case 15: return BarcodeFormat::PDF417;
	case 16: return BarcodeFormat::QRCode;
	case 17: return BarcodeFormat::MicroQRCode;
	case 18: return BarcodeFormat::RMQRCode;
	case 19: return BarcodeFormat::UPCA;
	case 20: return BarcodeFormat::UPCE;
	default: throw std::invalid_argument("Invalid BarcodeFormat");
	}
}

static int BarcodeFormatToArkts(BarcodeFormat format)
{
	// These have to be the names of the enum constants in the arkts code.
	switch (format) {
	case BarcodeFormat::None : return 0;
	case BarcodeFormat::Aztec : return 1;
	case BarcodeFormat::Codabar : return 2;
	case BarcodeFormat::Code39 : return 3;
	case BarcodeFormat::Code93 : return 4;
	case BarcodeFormat::Code128 : return 5;
	case BarcodeFormat::DataBar : return 6;
	case BarcodeFormat::DataBarExp : return 7;
	case BarcodeFormat::DataBarLtd : return 8;
	case BarcodeFormat::DataMatrix : return 9;
	case BarcodeFormat::DXFilmEdge : return 10;
	case BarcodeFormat::EAN8 : return 11;
	case BarcodeFormat::EAN13 : return 12;
	case BarcodeFormat::ITF : return 13;
	case BarcodeFormat::MaxiCode : return 14;
	case BarcodeFormat::PDF417 : return 15;
	case BarcodeFormat::QRCode : return 16;
	case BarcodeFormat::MicroQRCode : return 17;
	case BarcodeFormat::RMQRCode : return 18;
	case BarcodeFormat::UPCA : return 19;
	case BarcodeFormat::UPCE : return 20;
	default: throw std::invalid_argument("Invalid BarcodeFormat");
	}
}

static int ContentTypeNameToArkts(ContentType contentType)
{
	// These have to be the names of the enum constants in the arkts code.
	switch (contentType) {
	case ContentType::Text: return 0;
	case ContentType::Binary: return 1;
	case ContentType::Mixed: return 2;
	case ContentType::GS1: return 3;
	case ContentType::ISO15434: return 4;
	case ContentType::UnknownECI: return 5;
	default: throw std::invalid_argument("Invalid contentType");
	}
}

static int ArktsErrorTypeNumber(Error::Type errorType)
{
	// These have to be the names of the enum constants in the arkts code.
	switch (errorType) {
	case Error::Type::Format: return 0;
	case Error::Type::Checksum: return 1;
	case Error::Type::Unsupported: return 2;
	default: throw std::invalid_argument("Invalid errorType");
	}
}

static napi_value NewPosition(napi_env env, const Position& position)
{
    auto NewPoint = [&](const PointI& point) {
		napi_value object;
		napi_create_object(env, &object);
        napi_value x;
		napi_create_double(env, point.x, &x);
		napi_set_named_property(env, object, "x", x);
        napi_value y;
		napi_create_double(env, point.y, &y);
        napi_set_named_property(env, object, "y", y);
		return object;
	};
	napi_value Position;
	napi_create_object(env, &Position);
    napi_set_named_property(env, Position, "topLeft", NewPoint(position[0]));
	napi_set_named_property(env, Position, "topRight", NewPoint(position[1]));
	napi_set_named_property(env, Position, "bottomRight", NewPoint(position[2]));
	napi_set_named_property(env, Position, "bottomLeft", NewPoint(position[3]));
	napi_value orientation;
	napi_create_double(env, position.orientation(), &orientation);
	napi_set_named_property(env, Position, "orientation", orientation);
	return Position;
}

static napi_value NewArraybuffer(napi_env env, const std::vector<uint8_t>& byteArray)
{
	auto size = static_cast<size_t>(byteArray.size());
	void* data = nullptr;
	napi_value res;
	napi_create_arraybuffer(env, size, &data, &res);
	if (data != nullptr && size > 0) {
		memcpy(data, byteArray.data(), size);
	}
	return res;
}

static napi_value NewResult(napi_env env, const Barcode& result)
{
	napi_value Result;
	napi_create_object(env, &Result);
	bool valid = result.isValid();
	LOGD("Result: %s", valid ? "valid" : "invalid");
	napi_value format, text, contentType,
		orientation, ecLevel, symbologyIdentifier,
		sequenceSize, sequenceIndex, sequenceId,
		readerInit, lineCount, error;
	
	LOGD("Result: format: %{public}d", BarcodeFormatToArkts(result.format()));
	LOGD("Result: text: %{public}s", valid ? result.text().c_str() : "");
	LOGD("Result: contentType: %{public}d", ContentTypeNameToArkts(result.contentType()));
	LOGD("Result: orientation: %{public}d", result.orientation());
	LOGD("Result: ecLevel: %{public}s", valid ? result.ecLevel().c_str() : "");
	LOGD("Result: symbologyIdentifier: %{public}s", valid ? result.symbologyIdentifier().c_str() : "");
	LOGD("Result: sequenceSize: %{public}d", result.sequenceSize());
	LOGD("Result: sequenceIndex: %{public}d", result.sequenceIndex());
	LOGD("Result: sequenceId: %{public}s", valid ? result.sequenceId().c_str() : "");
	LOGD("Result: readerInit: %{public}d", result.readerInit());
	LOGD("Result: lineCount: %{public}d", result.lineCount());

	napi_create_int32(env, BarcodeFormatToArkts(result.format()), &format);
	napi_create_string_utf8(env, valid ? result.text().c_str() : "", NAPI_AUTO_LENGTH, &text);
	napi_create_int32(env, ContentTypeNameToArkts(result.contentType()), &contentType);
	napi_create_int32(env, result.orientation(), &orientation);
	napi_create_string_utf8(env, valid ? result.ecLevel().c_str() : "", NAPI_AUTO_LENGTH, &ecLevel);
	napi_create_string_utf8(env, valid ? result.symbologyIdentifier().c_str() : "", NAPI_AUTO_LENGTH, &symbologyIdentifier);
	napi_create_int32(env, result.sequenceSize(), &sequenceSize);
	napi_create_int32(env, result.sequenceIndex(), &sequenceIndex);
	napi_create_string_utf8(env, valid ? result.sequenceId().c_str() : "", NAPI_AUTO_LENGTH, &sequenceId);
	napi_create_int32(env, result.readerInit(), &readerInit);
	napi_create_int32(env, result.lineCount(), &lineCount);

	napi_create_object(env, &error);
	napi_value msg, type;
	napi_create_string_utf8(env, valid ? "" : result.error().msg().c_str(), NAPI_AUTO_LENGTH, &msg);
	napi_create_int32(env, valid ? 0 : ArktsErrorTypeNumber(result.error().type()), &type);
	napi_set_named_property(env, error, "type", type);
	napi_set_named_property(env, error, "message", msg);

	napi_set_named_property(env, Result, "format", format);
	napi_set_named_property(env, Result, "bytes", valid ? NewArraybuffer(env, result.bytes()) : nullptr);
	napi_set_named_property(env, Result, "text", valid ? text : nullptr);
	napi_set_named_property(env, Result, "contentType", contentType);
	napi_set_named_property(env, Result, "position", NewPosition(env, result.position()));
	napi_set_named_property(env, Result, "orientation", orientation);
	napi_set_named_property(env, Result, "ecLevel", valid ? ecLevel : nullptr);
	napi_set_named_property(env, Result, "symbologyIdentifier", valid ? symbologyIdentifier : nullptr);
	napi_set_named_property(env, Result, "sequenceSize", sequenceSize);
	napi_set_named_property(env, Result, "sequenceIndex", sequenceIndex);
	napi_set_named_property(env, Result, "sequenceId", valid ? sequenceId : nullptr);
	napi_set_named_property(env, Result, "readerInit", readerInit);
	napi_set_named_property(env, Result, "lineCount", lineCount);
	napi_set_named_property(env, Result, "error", valid ? nullptr : error);
	return Result;
}

static Binarizer BinarizerFromNumber(int32_t tag)
{
	switch (tag) {
		case 0 :    return Binarizer::LocalAverage;
		case 1 : return Binarizer::GlobalHistogram;
		case 2 :  return Binarizer::FixedThreshold;
		case 3 :        return Binarizer::BoolCast;
		default: throw std::invalid_argument("Invalid binarizer name");
	}
}

static EanAddOnSymbol EanAddOnSymbolFromNumber(int32_t tag)
{
	switch (tag) {
		case 0 :  return EanAddOnSymbol::Ignore;
		case 1 :    return EanAddOnSymbol::Read;
		case 2 : return EanAddOnSymbol::Require;
		default: throw std::invalid_argument("Invalid eanAddOnSymbol name");
	}
}

static TextMode TextModeFromNumber(int32_t tag)
{
	switch (tag) {
		case 0 :   return TextMode::Plain;
		case 1 :     return TextMode::ECI;
		case 2 :     return TextMode::HRI;
		case 3 : return TextMode::Escaped;
		case 4 :     return TextMode::Hex;
		case 5 :  return TextMode::HexECI;
		default: throw std::invalid_argument("Invalid textMode name");
	}
}

static bool get_bool_from_object(napi_env env, napi_value opts, const char *name)
{
	napi_value res;
    napi_status status = napi_get_named_property(env, opts, name, &res);
	if (status != napi_ok) {
		return false;
	}
	bool res_bool;
	status = napi_get_value_bool(env, res, &res_bool);
	if (status != napi_ok) {
		return false;
	}
	return res_bool;
}

static int32_t get_int32_from_object(napi_env env, napi_value opts, const char *name)
{
	napi_value res;
    napi_get_named_property(env, opts, name, &res);
	int32_t res_int32;
	napi_status status = napi_get_value_int32(env, res, &res_int32);
	if (status != napi_ok) {
		return 0;
	}
	return res_int32;
}

static BarcodeFormats get_format_from_opts(napi_env env, napi_value opts, const char *name)
{
	napi_value res;
	napi_get_named_property(env, opts, name, &res);
	bool isArray = false;
	napi_is_array(env, res, &isArray);
	if (!isArray){
		napi_throw_error(env, nullptr, "");
        return {};
	}
	uint32_t arrayLen;
	napi_get_array_length(env, res, &arrayLen);
	std::vector<BarcodeFormat> ret;
	for (uint32_t i = 0; i < arrayLen; ++i) {
		napi_value element;
		napi_get_element(env, res, i, &element);
		int32_t formatInt;
		napi_get_value_int32(env, element, &formatInt);
		LOGD("formatInt: %{public}d", formatInt);
		ret.push_back(ArktsToBarcodeFormat(formatInt));
	}
	return ret;
}

static ReaderOptions CreateReaderOptions(napi_env env, napi_value opts)
{
	LOGD("CreateReaderOptions");
	LOGD("CreateReaderOptions: formats: %{public}d", get_format_from_opts(env, opts, "formats").size());
	LOGD("CreateReaderOptions: tryHarder: %{public}d", get_bool_from_object(env, opts, "tryHarder"));
	LOGD("CreateReaderOptions: tryRotate: %{public}d", get_bool_from_object(env, opts, "tryRotate"));
	LOGD("CreateReaderOptions: tryInvert: %{public}d", get_bool_from_object(env, opts, "tryInvert"));
	LOGD("CreateReaderOptions: tryDownscale: %{public}d", get_bool_from_object(env, opts, "tryDownscale"));
	LOGD("CreateReaderOptions: tryDenoise: %{public}d", get_bool_from_object(env, opts, "tryDenoise"));
	LOGD("CreateReaderOptions: isPure: %{public}d", get_bool_from_object(env, opts, "isPure"));
	LOGD("CreateReaderOptions: binarizer: %{public}d", get_int32_from_object(env, opts, "binarizer"));
	LOGD("CreateReaderOptions: downscaleThreshold: %{public}d", get_int32_from_object(env, opts, "downscaleThreshold"));
	LOGD("CreateReaderOptions: downscaleFactor: %{public}d", get_int32_from_object(env, opts, "downscaleFactor"));
	LOGD("CreateReaderOptions: minLineCount: %{public}d", get_int32_from_object(env, opts, "minLineCount"));
	LOGD("CreateReaderOptions: maxNumberOfSymbols: %{public}d", get_int32_from_object(env, opts, "maxNumberOfSymbols"));
	LOGD("CreateReaderOptions: tryCode39ExtendedMode: %{public}d", get_bool_from_object(env, opts, "tryCode39ExtendedMode"));
	LOGD("CreateReaderOptions: returnErrors: %{public}d", get_bool_from_object(env, opts, "returnErrors"));
	LOGD("CreateReaderOptions: eanAddOnSymbol: %{public}d", get_int32_from_object(env, opts, "eanAddOnSymbol"));
	LOGD("CreateReaderOptions: textMode: %{public}d", get_int32_from_object(env, opts, "textMode"));
	return ReaderOptions()
		.formats(get_format_from_opts(env, opts, "formats"))
		.tryHarder(get_bool_from_object(env, opts, "tryHarder"))
		.tryRotate(get_bool_from_object(env, opts, "tryRotate"))
		.tryInvert(get_bool_from_object(env, opts, "tryInvert"))
		.tryDownscale(get_bool_from_object(env, opts, "tryDownscale"))
		.tryDenoise(get_bool_from_object(env, opts, "tryDenoise"))
		.isPure(get_bool_from_object(env, opts, "isPure"))
		.binarizer(BinarizerFromNumber(get_int32_from_object(env, opts, "binarizer")))
		.downscaleThreshold(get_int32_from_object(env, opts, "downscaleThreshold"))
		.downscaleFactor(get_int32_from_object(env, opts, "downscaleFactor"))
		.minLineCount(get_int32_from_object(env, opts, "minLineCount"))
		.maxNumberOfSymbols(get_int32_from_object(env, opts, "maxNumberOfSymbols"))
		.tryCode39ExtendedMode(get_bool_from_object(env, opts, "tryCode39ExtendedMode"))
		.returnErrors(get_bool_from_object(env, opts, "returnErrors"))
		.eanAddOnSymbol(EanAddOnSymbolFromNumber(get_int32_from_object(env, opts, "eanAddOnSymbol")))
		.textMode(TextModeFromNumber(get_int32_from_object(env, opts, "textMode")));
}

static napi_value Read(napi_env env, ImageView image, const ReaderOptions& opts)
{
	try {
		LOGD("Starting ReadBarcodes, image size: %{public}dx%{public}d", image.width(), image.height());
		auto startTime = std::chrono::high_resolution_clock::now();
		auto barcodes = ReadBarcodes(image, opts);
		auto duration = std::chrono::high_resolution_clock::now() - startTime;
		auto time = std::chrono::duration_cast<std::chrono::milliseconds>(duration).count();
		LOGD("ReadBarcodes completed in %{public}lld ms, found %{public}zu barcodes", time, barcodes.size());

        napi_value lastReadTime;
		napi_create_int32(env, time, &lastReadTime);
		
		napi_value array;
		napi_create_array(env, &array);
        if (!barcodes.empty()) {
			LOGD("Processing %{public}zu barcode results", barcodes.size());
			for (size_t i = 0; i < barcodes.size(); ++i) {
				const auto& barcode = barcodes[i];
                napi_value item = NewResult(env, barcode);
				napi_set_element(env, array, i, item);
			}
		} else {
			LOGD("No barcodes found");
		}
		
		napi_value res;
		napi_create_object(env, &res);
		napi_set_named_property(env, res, "time", lastReadTime);
		napi_set_named_property(env, res, "res", array);
		return res;
	} catch (const std::exception& e) {
		napi_throw_error(env, nullptr, e.what());
		return nullptr;
	} catch (...) {
		napi_throw_error(env, nullptr, "Unknown exception");
		return nullptr;
	}
}

napi_value Arkts_zxingcpp_BarcodeReader_readBitmap(napi_env env, napi_callback_info info) 
{
	size_t size = 7;
	napi_value args[7] = {nullptr};
	napi_get_cb_info(env, info, &size, args, nullptr, nullptr);
	// 读取pixelmap数据
	napi_value pixelmapNapi = args[0];
	OH_PixelmapNative *pixelmap = nullptr;
	int rc = OH_PixelmapNative_ConvertPixelmapNativeFromNapi(env, pixelmapNapi, &pixelmap);
	if (rc != 0){
		napi_throw_error(env, nullptr, "Failed to convert to OpenharmonyPixelmap");
		return nullptr;
	}
	OH_Pixelmap_ImageInfo *imageInfo = nullptr;
	rc = OH_PixelmapImageInfo_Create(&imageInfo);
	if (rc != 0){
		OH_PixelmapNative_Release(pixelmap);
		napi_throw_error(env, nullptr, "Failed to create image info");
		return nullptr;
	}
	rc = OH_PixelmapNative_GetImageInfo(pixelmap, imageInfo);
    if (rc != 0){
		OH_PixelmapImageInfo_Release(imageInfo);
		OH_PixelmapNative_Release(pixelmap);
		napi_throw_error(env, nullptr, "Failed to get image info from OpenharmonyPixelmap");
		return nullptr;
	}
	int32_t pixelFormat;
	uint32_t width, height, rowStride;
    OH_PixelmapImageInfo_GetWidth(imageInfo, &width);
    OH_PixelmapImageInfo_GetHeight(imageInfo, &height);
	OH_PixelmapImageInfo_GetRowStride(imageInfo, &rowStride);
	rc = OH_PixelmapImageInfo_GetPixelFormat(imageInfo, &pixelFormat);
    if (rc != 0){
		OH_PixelmapImageInfo_Release(imageInfo);
		OH_PixelmapNative_Release(pixelmap);
		napi_throw_error(env, nullptr, "Failed to get pixel format from OpenharmonyPixelmap");
		return nullptr;
	}
    OH_PixelmapImageInfo_Release(imageInfo);
	
	ImageFormat fmt = ImageFormat::None;
	switch (pixelFormat) {
	case PIXEL_FORMAT_ALPHA_8 : fmt = ImageFormat::Lum; break;
	case PIXEL_FORMAT_RGBA_8888 : fmt = ImageFormat::RGBA; break;
	default: 
		OH_PixelmapNative_Release(pixelmap);
		napi_throw_error(env, nullptr, "Unsupported image format in OpenharmonyPixelmap");
		return nullptr;
	}
	// 读取rect/rotation数据
	napi_value rect_left_napi = args[1];
	napi_value rect_top_napi = args[2];
	napi_value rect_width_napi = args[3];
	napi_value rect_height_napi = args[4];
    napi_value rotation_napi = args[5];
	int32_t rect_left, rect_top, rect_width, rect_height, rotation;
	napi_get_value_int32(env, rect_left_napi, &rect_left);
	napi_get_value_int32(env, rect_top_napi, &rect_top);
	napi_get_value_int32(env, rect_width_napi, &rect_width);
	napi_get_value_int32(env, rect_height_napi, &rect_height);
	napi_get_value_int32(env, rotation_napi, &rotation);

	// 根据像素格式计算正确的缓冲区大小
	size_t bufferSize = 0;
	switch (pixelFormat) {
		case PIXEL_FORMAT_ALPHA_8:
			bufferSize = rowStride * height; // 1字节/像素
			break;
		case PIXEL_FORMAT_RGBA_8888:
			bufferSize = rowStride * height; // rowStride已经包含了4字节/像素
			break;
		default:
			bufferSize = rowStride * height;
			break;
	}
	
	LOGD("Allocating buffer, size: %{public}zu, width: %{public}u, height: %{public}u, rowStride: %{public}u", 
	     bufferSize, width, height, rowStride);
	
	// 分配内存并读取像素数据
	uint8_t *pixels = new uint8_t[bufferSize];
	size_t readSize = bufferSize;
	rc = OH_PixelmapNative_ReadPixels(pixelmap, pixels, &readSize);
	if (rc != 0) {
		LOGE("Failed to read pixels, rc: %{public}d, bufferSize: %{public}zu, readSize: %{public}zu", 
		     rc, bufferSize, readSize);
		delete[] pixels;
		OH_PixelmapNative_Release(pixelmap);
		napi_throw_error(env, nullptr, "Failed to read pixel data");
		return nullptr;
	}
	
	LOGD("Successfully read pixels, readSize: %{public}zu", readSize);
	
	auto image = ImageView{pixels, (int)width, (int)height, fmt, (int)rowStride}
	.cropped(rect_left, rect_top, rect_width, rect_height)
	.rotated(rotation);
    
	// 获取options
	napi_value options = args[6];
	napi_value result = Read(env, image, CreateReaderOptions(env, options));
	
	// 清理资源
	delete[] pixels;
	OH_PixelmapNative_Release(pixelmap);
	
	return result;
}


EXTERN_C_START
static napi_value Init(napi_env env, napi_value exports)
{
    napi_property_descriptor desc[] = {
        { "readBitmap", nullptr, Arkts_zxingcpp_BarcodeReader_readBitmap, nullptr, nullptr, nullptr, napi_default, nullptr }
    };
    napi_define_properties(env, exports, sizeof(desc) / sizeof(desc[0]), desc);
    return exports;
}
EXTERN_C_END

static napi_module ZXingCppModule = {
    .nm_version = 1,
    .nm_flags = 0,
    .nm_filename = nullptr,
    .nm_register_func = Init,
    .nm_modname = "zxingcpp",
    .nm_priv = ((void*)0),
    .reserved = { 0 },
};

extern "C" __attribute__((constructor)) void RegisterZxingcppModule(void)
{
    napi_module_register(&ZXingCppModule);
}
