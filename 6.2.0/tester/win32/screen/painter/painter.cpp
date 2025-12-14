// painter.cpp : implementation file
//

#include "stdafx.h"
#include "painter.h"

#include <sampler/cpp/g2client_decoder.h>
#include <screen/frame_buffer/frame_buffer.h>

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

using namespace client;

//////////////////////////////////////////////////////////////////////////

painter::painter(HWND focusHwnd, const CSize& sizePort)
    : _focusHwnd(focusHwnd)
    , _sizePort(sizePort)
    , _initialized(false)
    , _backgndDIB(NULL)
    , _mediateDIB(NULL)
    , _backgndBuffer(NULL)
    , _mediateBuffer(NULL)
    , _bufferScaler(NULL)
    , _layerOSD(NULL)
{

}

painter::~painter(void)
{
    finalize();
}

//////////////////////////////////////////////////////////////////////////

bool painter::initialize(void)
{
    finalize();

    try {
        _painterDC.CreateDC(_T("DISPLAY"), NULL, NULL, NULL);
        if (!_painterDC.GetSafeHdc()) {
            throw false;
        }

        const CSize& sizePort = _sizePort;

        prepare_bitmap_info(sizePort.cx, sizePort.cy, 32, _backgndInfo);
        _backgndDIB = ::CreateDIBSection(_painterDC, &_backgndInfo, DIB_RGB_COLORS, &_backgndBuffer, NULL, 0);

        prepare_bitmap_info(sizePort.cx, sizePort.cy, 32, _mediateInfo);
        _mediateDIB = ::CreateDIBSection(_painterDC, &_mediateInfo, DIB_RGB_COLORS, &_mediateBuffer, NULL, 0);

        if (_surfaceBackgnd.CreateCompatibleDC(&_painterDC)) {
            _surfaceBackgnd.SelectObject(_backgndDIB);
        }

        if (_surfaceMediate.CreateCompatibleDC(&_painterDC)) {
            _surfaceMediate.SelectObject(_mediateDIB);
        }

        /////////////////////////////////////////

        _layerOSD = new layer_osd(_focusHwnd, &_surfaceBackgnd);
        _layerOSD->initialize();

        _layerOSD->append(new osd_element_text(osd_element_base::OSD_ELEMENT_TITLE));
        _layerOSD->append(new osd_element_text(osd_element_base::OSD_ELEMENT_MESSAGE));
        _layerOSD->append(new osd_element_text(osd_element_base::OSD_ELEMENT_TIME));
        _layerOSD->append(new osd_element_text_in(osd_element_base::OSD_ELEMENT_TEXT_IN));
        _layerOSD->append(new osd_element_background());
        _layerOSD->append(new osd_element_border());

        _initialized = true;
        _status = INITIALIZED;
    }
    catch(...) {
        assert(!"failed initialize painter");
    }

    return _initialized;
}

bool painter::finalize(void)
{
    _initialized = false;

    if (_layerOSD) {
        _layerOSD->finalize();
    }
    SAFE_DELETE(_layerOSD);

    _surfaceMediate.DeleteDC();
    _surfaceBackgnd.DeleteDC();
    _painterDC.DeleteDC();
    if (_backgndDIB) {
        DeleteObject(_backgndDIB);
        _backgndDIB = NULL;
    }
    if (_mediateDIB) {
        DeleteObject(_mediateDIB);
        _mediateDIB = NULL;
    }
    _status = FINALIZED;

    return true;
}

CDC* painter::get_dc(void)
{
    return (_surfaceMediate.GetSafeHdc()) ? &_surfaceMediate : NULL;
}

HDC painter::get_hdc(void)
{
    return (_surfaceMediate.GetSafeHdc()) ? _surfaceMediate.GetSafeHdc() : NULL;
}

bool painter::draw_image(const G2DECODER_VIDEO_RESULT_V3& result, const CRect& dstRect)
{
    if (_surfaceMediate.GetSafeHdc() == NULL) return false;

    int  dst_cx = dstRect.Width(), dst_cy = dstRect.Height();
    int dst_len = g2decoder::picture_buf_len(dst_cx, dst_cy, G2DECODER_VIDEO_PIX_FORMAT::RGB32);
    if (static_cast<int>(_bufferScaler.size()) < dst_len) _bufferScaler.resize(dst_len);
    if (dst_len == 0) { return false; }

    g2decoder::picture_scale(&_bufferPic, G2DECODER_VIDEO_PIX_FORMAT::RGB32, dst_cx, dst_cy,
                             &_bufferScaler[0], (int)_bufferScaler.size(), G2DECODER_VIDEO_SCALER_PARAM::BILINEAR,
                             &result._pic, G2DECODER_VIDEO_PIX_FORMAT::YV12,
                             result._res.cx,
                             result._res.cy,
                             result._color_space,
                             result._color_range);

    const unsigned char* dst_data = _bufferPic.data[0];
    const int dst_pitch = _bufferPic.linesize[0] / 4;

    BITMAPINFO bi;
    prepare_bitmap_info(dst_pitch, dst_cy, 32, bi);
    bi.bmiHeader.biHeight = -(bi.bmiHeader.biHeight);
    bool res = (::SetDIBitsToDevice(_surfaceMediate,
                dstRect.left, dstRect.top, dstRect.Width(), dstRect.Height(),
                0, 0, 0, dst_cy,
                dst_data,
                &bi,
                DIB_RGB_COLORS) != GDI_ERROR);

    return res;
}

bool painter::draw_bitmap(HBITMAP* bitmap, const CRect& dstRect, const CRect& srcRect)
{
    if (bitmap == NULL) return false;
    if (dstRect.IsRectEmpty()) return false;

    bool result = false;
    if (CDC* pDC = get_dc()) {
        CDC memDC;
        memDC.CreateCompatibleDC(pDC);
        HBITMAP* oldBmp = (HBITMAP*)memDC.SelectObject(bitmap);
        int  oldBltMode = memDC.SetStretchBltMode(HALFTONE);

        pDC->StretchBlt(dstRect.left, dstRect.top, dstRect.Width(), dstRect.Height(),
                        &memDC, 0, 0, srcRect.Width(), srcRect.Height(),
                        SRCCOPY);

        memDC.SelectObject(oldBmp);
        memDC.DeleteDC();

        result = true;
    }
    return result;
}

bool painter::draw_border(const CRect& rect, COLORREF color, size_t border)
{
    if (_layerOSD == NULL) return false;

    _layerOSD->set_border(rect, color, border);

    return true;
}

bool painter::draw_title(const std::wstring& string, const CRect& rect, COLORREF color, unsigned int format, bool outline /*= true*/)
{
    if (_layerOSD == NULL) return false;

    _layerOSD->set_title(string, rect, color, format, outline);

    return true;
}

bool painter::draw_time(const std::wstring& string, const CRect& rect, COLORREF color, unsigned int format, bool outline /*= true*/)
{
    if (_layerOSD == NULL) return false;

    _layerOSD->set_time(string, rect, color, format, outline);

    return true;
}

bool painter::draw_message(const std::wstring& string, const CRect& rect, COLORREF color)
{
    if (_layerOSD == NULL) return false;

    _layerOSD->set_message(string, rect, color);

    return true;
}

bool painter::draw_background(const CRect& rect, COLORREF color)
{
    if (_layerOSD == NULL) return false;

    _layerOSD->set_background(rect, color);

    return true;
}

bool painter::fill_rect(const CRect& rect, COLORREF color)
{
    if (_surfaceMediate.GetSafeHdc() == NULL) return false;
    if (rect.IsRectEmpty()) return true;

    _surfaceMediate.FillSolidRect(rect, color);

    return true;
}

bool painter::clear_osd(const CRect& rect, COLORREF color)
{
    return fill_rect(rect, color);
}

bool painter::render(const CRect& rect)
{
    if (_surfaceBackgnd.GetSafeHdc() == NULL) return false;
    if (_surfaceMediate.GetSafeHdc() == NULL) return false;

    BOOL succeeded = _surfaceBackgnd.BitBlt(rect.left, rect.top,
                                            rect.Width(), rect.Height(),
                                            &_surfaceMediate,
                                            rect.left, rect.top,
                                            SRCCOPY);

    if (succeeded) {
        if (_layerOSD) {
            _layerOSD->render();
        }
    }

    return (succeeded == TRUE);
}

bool painter::present(void)
{
    if (_focusHwnd == NULL ||
        ::IsWindow(_focusHwnd) != TRUE) {
        return false;
    }

    CRect rect;
    ::GetClientRect(_focusHwnd, &rect);

    return present(rect);
}

bool painter::present(const CRect& rect)
{
    if (_surfaceBackgnd.GetSafeHdc() == NULL) return false;

    BOOL succeeded = FALSE;
    if (HDC hDC = ::GetDC(_focusHwnd)) {
        succeeded = ::BitBlt(hDC, rect.left, rect.top,
                             rect.Width(), rect.Height(),
                             _surfaceBackgnd,
                             rect.left, rect.top,
                             SRCCOPY);
        ::ReleaseDC(_focusHwnd, hDC);
    }
    return (succeeded == TRUE);
}

bool painter::capture(CBitmap& bitmap, const CRect& rctDst, const CRect& rctSrc)
{
    return true;
}

void painter::prepare_text_in(const CRect& rect)
{
    if (_layerOSD != NULL) _layerOSD->prepare_text_in(rect);
}

bool painter::push_text_in_text(const std::wstring& string, const CRect& rect, COLORREF color, unsigned int format, bool outline /*= false*/)
{
    if (_layerOSD == NULL) return false;

    _layerOSD->push_text_in_text(string, rect, color, format, outline);

    return true;
}

//////////////////////////////////////////////////////////////////////////

void painter::prepare_bitmap_info(int cx, int cy, int bpp, BITMAPINFO& bi)
{
    bi.bmiHeader.biSize          = sizeof(BITMAPINFOHEADER);
    bi.bmiHeader.biPlanes        = 1;
    bi.bmiHeader.biBitCount      = bpp;
    bi.bmiHeader.biCompression   = BI_RGB;
    bi.bmiHeader.biXPelsPerMeter = 0;
    bi.bmiHeader.biYPelsPerMeter = 0;
    bi.bmiHeader.biClrUsed       = 0;
    bi.bmiHeader.biClrImportant  = 0;
    bi.bmiHeader.biWidth         = cx;
    bi.bmiHeader.biHeight        = cy;
    bi.bmiHeader.biSizeImage     = ((((cx * bpp) + 31) & ~31) >> 3) * cy;
}
