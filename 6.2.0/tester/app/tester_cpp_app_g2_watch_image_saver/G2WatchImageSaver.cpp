// G2WatchImageOneSaver.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"

#include <include/g2_foundation.h>
#include <include/g2_main.h>
#include <sampler/cpp/g2client_decoder.h>
#include <sampler/cpp/g2client_watch.h>
#include <sampler/cpp/g2client_watch_listener.h>
#include <boost/algorithm/string.hpp>
#include <boost/exception/all.hpp>
#include <boost/filesystem.hpp>
#include <boost/program_options.hpp>
#include <boost/thread/condition_variable.hpp>
#include <exception>
#include <iostream>
#include <string>
#include <GdiPlus.h>

#pragma comment( lib, "gdiplus" )

using namespace Gdiplus;

//////////////////////////////////////////////////////////////////////////

struct ErrorCode {
    enum ERROR_TYPE {
        ERROR_NO = 0,
        ERROR_UNKNOWN = -1,
        ERROR_INVALID_CHANNEL = -2,
        ERROR_CONNECT_FAILED = -3,
        ERROR_DECODING_FAILED = -4,
        ERROR_SAVE_IMAGE_FAILED = -5,
        ERROR_INVALID_FILENAME = -6,
        ERROR_INVALID_ARGUMENT = -7,
    };
};

class adaptorFixture : public client::g2watch_listener
{
public:
    struct OPTIONS {
        OPTIONS(void)
            : ni()
            , streams()
            , quality(100)
            , timeout(120)
            , filename()
        {
            memset(&ni, 0, sizeof(ni));
            ni._address_type = G2NETWORK_INFO::ADDRESS_TYPE_IPV4;
        }
        G2NETWORK_INFO ni;
        std::set<std::pair<int, int> > streams;
        int quality;
        int timeout;
        std::wstring filename;
    };
public:
    explicit adaptorFixture(client::g2watch* adaptor)
        : _adaptor(adaptor)
        , _options()
        , _code(ErrorCode::ERROR_UNKNOWN)
        , _continue(true)
        , _condEntered(false)
    {
        _decoder.startup(2);
    }
public:
    const OPTIONS& options(void) const { return _options; }
          OPTIONS& options(void) { return _options; }
    bool is_continue(void) const { return _continue; }
    void cleanup(void) { _decoder.cleanup(); }
    int code(void) const { return _code; }
protected:
    client::g2watch* _adaptor;
    OPTIONS _options;
    int _code;
    bool _continue;
    bool _condEntered;
    mutable boost::mutex _mutex;
    boost::condition_variable_any _cond;
private:
    client::g2decoder _decoder;
    std::vector<unsigned char> _bufDecode;
    std::vector<unsigned char> _bufFilter;
public:
    bool operation(void)
    {
        boost::unique_lock<boost::mutex> lock(_mutex);

        _code = ErrorCode::ERROR_UNKNOWN;
        _condEntered = false;
        int channel = _adaptor->connect_ras(options().ni);
        if (channel >= 0) {
            if (_condEntered) {
                _condEntered = false;
            }
            else {
                _cond.timed_wait(lock, boost::posix_time::seconds(options().timeout));
                _condEntered = false;
            }

            if (_adaptor->is_disconnectable(channel)) {
                _adaptor->disconnect(channel);
            }

            lock.unlock();

            for ( ; _adaptor->is_disconnecting(channel); ) {
                boost::this_thread::sleep(boost::posix_time::milliseconds(1));
            }

            lock.lock();
        }
        else {
            _code = ErrorCode::ERROR_INVALID_CHANNEL;
            std::cout << "error: connect failed.." << std::endl;
        }
        return (_code == ErrorCode::ERROR_NO);
    }
    void decompress(const G2FRAME& frame)
    {
        size_t buf_len = frame._width * frame._height * 4;
        if (_bufDecode.size() < buf_len) {
            _bufDecode.resize(buf_len);
            _bufFilter.resize(buf_len);
        }
        G2DECODER_VIDEO_PARAM param = { 0 };
        param._frame = &frame;
        param._format = G2DECODER_VIDEO_PIX_FORMAT::RGB32;
        param._buf_decompress = &_bufDecode[0];
        param._buf_filter = &_bufFilter[0];
        param._buf_decompress_len = static_cast<unsigned int>(_bufDecode.size());
        param._buf_filter_len = static_cast<unsigned int>(_bufFilter.size());
        param._decoder_id = 0;
        param._threads = 0;
        if (_decoder.decompress(param)) {
            _code = saveToImage(param._buf_decompress, param._result._width, param._result._height);
        }
        else {
            _code = ErrorCode::ERROR_DECODING_FAILED;
            std::cout << "error: decoding failed.. (" << param._result._result << ")" << std::endl;
        }
    }
    int saveToImage(const unsigned char* data, int width, int height)
    {
        try {
            boost::filesystem::wpath path(options().filename);
            if (path.has_filename()) {
                Bitmap bitmap(width, height, PixelFormat32bppRGB);
                BitmapData bitmapData;
                Rect rect(0, 0, width, height);
                bitmap.LockBits(&rect, ImageLockModeWrite, PixelFormat32bppRGB, &bitmapData);
                memcpy(bitmapData.Scan0, data, bitmapData.Stride * bitmapData.Height);
                bitmap.UnlockBits(&bitmapData);

                boost::filesystem::wpath temp = path.parent_path();
                if (temp.empty()) {
                    temp = boost::filesystem::current_path();
                }
                else if (boost::filesystem::is_directory(temp) != true) {
                    boost::filesystem::create_directories(temp);
                }
                if (temp.has_relative_path()) {
                    temp = boost::filesystem::canonical(temp);
                }
                temp /= path.stem();
                std::wstring ext = path.extension().wstring();
                boost::algorithm::to_lower(ext);
                bool ret = false;
                if (ext == L".bmp") {
                    std::wstring filename = temp.concat(ext).wstring();
                    ret = saveToBmp(&bitmap, filename);
                }
                else if (ext == L".png") {
                    std::wstring filename = temp.concat(ext).wstring();
                    ret = saveToPng(&bitmap, filename);
                }
                else {
                    std::wstring filename = temp.concat(L".jpg").wstring();
                    ret = saveToJpeg(&bitmap, filename, options().quality);
                }
                if (ret) {
                    return ErrorCode::ERROR_NO;
                }
            }
            else {
                return ErrorCode::ERROR_INVALID_FILENAME;
            }
        }
        catch (const boost::exception& e) {
            std::cout << "error: save to image - " << boost::diagnostic_information(e) << std::endl;
        }
        catch (const std::exception& e) {
            std::cout << "error: save to image - " << e.what() << std::endl;
        }
        catch (...) {
            std::cout << "error: save to image" << std::endl;
        }
        return ErrorCode::ERROR_SAVE_IMAGE_FAILED;
    }
    bool saveToBmp(Image* image, const std::wstring& filename)
    {
        CLSID clsid;
        if (image != NULL && getEncoderClsid(L"image/bmp", clsid)) {
            return (image->Save(filename.c_str(), &clsid) == Ok);
        }
        return false;
    }
    bool saveToPng(Image* image, const std::wstring& filename)
    {
        CLSID clsid;
        if (image != NULL && getEncoderClsid(L"image/png", clsid)) {
            return (image->Save(filename.c_str(), &clsid) == Ok);
        }
        return false;
    }
    bool saveToJpeg(Image* image, const std::wstring& filename, int quality)
    {
        CLSID clsid;
        if (image != NULL && getEncoderClsid(L"image/jpeg", clsid)) {
            EncoderParameters params;
            params.Count = 1;
            params.Parameter[0].Guid = EncoderQuality;
            params.Parameter[0].Type = EncoderParameterValueTypeLong;
            params.Parameter[0].NumberOfValues = 1;
            params.Parameter[0].Value = &quality;
            return (image->Save(filename.c_str(), &clsid, &params) == Ok);
        }
        return false;
    }
    bool getEncoderClsid(const std::wstring& mime, CLSID& clsid)
    {
        unsigned int num, size;
        ::GetImageEncodersSize(&num, &size);
        if (size == 0) {
            return false;
        }
        ImageCodecInfo* ci = (ImageCodecInfo*)(malloc(size));
        if (ci == NULL) {
            return false;
        }
        ::GetImageEncoders(num, size, ci);
        bool ret = false;
        for (unsigned int i = 0; i < num; ++i) {
            if (wcscmp(ci[i].MimeType, mime.c_str()) == 0) {
                clsid = ci[i].Clsid;
                ret = true;
                break;
            }
        }
        free(ci);
        return ret;
    }
public:
    virtual void on_g2watch_connected(G2HWATCH handle, int channel)
    {
        wprintf(L"(%d) connected..\n", channel);
        _adaptor->set_camera_stream_set(channel, options().streams, options().streams);
    }
    virtual void on_g2watch_disconnected(G2HWATCH handle, int channel, G2DISCONNECT_REASON::TYPE reason)
    {
        boost::unique_lock<boost::mutex> lock(_mutex);

        G2STRING_128 s = { 0 };
        g2_get_string_disconnect_reason(reason, &s);
        if (s._len) {
            wprintf(L"(%d) disconnected.. %s (%d)\n", channel, s._string, reason);
        }
        if (reason == G2DISCONNECT_REASON::INVALID_VERSION ||
            reason == G2DISCONNECT_REASON::LOGIN_FAIL ||
            reason == G2DISCONNECT_REASON::NO_AUTHORITY ||
            reason == G2DISCONNECT_REASON::NOT_SUPPORT_PRODUCT) {
            _continue = false;
        }
        if (reason != G2DISCONNECT_REASON::LOGOUT) {
            _code = ErrorCode::ERROR_CONNECT_FAILED;
        }
        _condEntered = true;
        _cond.notify_all();
    }
    virtual void on_g2watch_receive_frame_data(G2HWATCH handle, int channel, const G2FRAME& frame)
    {
        wprintf(L"(%d) receive frame data.. camera: %u, stream: %u, res: %u x %u\n", channel, frame._index._channel, frame._index._stream_id, frame._width, frame._height);
        decompress(frame);
        _adaptor->disconnect(channel);
    }
    virtual void on_g2watch_receive_event(G2HWATCH handle, int channel, const G2EVENT_INFO& ei) {}
    virtual void on_g2watch_receive_device_status(G2HWATCH handle, int channel, const G2DEVICE_STATUS& status) {}
    virtual void on_g2watch_receive_ptz_preset(G2HWATCH handle, int channel, int camera, const G2LIVE_PTZ_PRESET& preset) {}
    virtual void on_g2watch_receive_ptz_menu(G2HWATCH handle, int channel, int camera, const G2LIVE_PTZ_MENU& menu) {}
    virtual void on_g2watch_receive_camera_title_idr(G2HWATCH handle, int channel, int camera, const std::wstring& title) {}
    virtual void on_g2watch_receive_text_in(G2HWATCH handle, int channel, const G2TEXT_IN& data) {}
    virtual void on_g2watch_receive_network_camera_information(G2HWATCH handle, int channel) {}
    virtual void on_g2watch_receive_audio_out_not_available(G2HWATCH handle, int channel) {}
    virtual void on_g2watch_receive_command_result_control_color_status(G2HWATCH handle, int channel, int camera, const G2LIVE_COMMAND_CONTROL_COLOR& control, const G2LIVE_COMMAND_CONTROL_COLOR_RANGE& range) {}
    virtual void on_g2watch_receive_command_result_control_color(G2HWATCH handle, int channel, int camera, const G2LIVE_COMMAND_CONTROL_COLOR& control, G2LIVE_COMMAND_RESULT::TYPE result) {}
    virtual void on_g2watch_receive_command_result_control_ptz_status(G2HWATCH handle, int channel, int camera, const G2LIVE_COMMAND_CONTROL_PTZ& control, const G2LIVE_COMMAND_CONTROL_PTZ_RANGE& range) {}
    virtual void on_g2watch_receive_command_result_control_ptz(G2HWATCH handle, int channel, int camera, G2LIVE_COMMAND_RESULT::TYPE result) {}
    virtual void on_g2watch_receive_network_alarm_result(G2HWATCH handle, int channel, const G2LIVE_NETWORK_ALARM_RESULT& result) {}
    virtual void on_g2watch_receive_elevator_status_info_response(G2HWATCH handle, int channel, unsigned int seq_number) {}
    virtual void on_g2watch_receive_instant_recording_start(G2HWATCH handle, int channel, const G2PARAM_INSTANT_RECORDING_CHANNEL_STATUS& status) {}
    virtual void on_g2watch_receive_instant_recording_stop(G2HWATCH handle, int channel, G2INSTANT_RECORDING_RESULT::TYPE result) {}
    virtual void on_g2watch_receive_instant_recording_status(G2HWATCH handle, int channel, const G2PARAM_INSTANT_RECORDING_CHANNEL_STATUS& status) {}
    virtual void on_g2watch_audio_streaming_started(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_audio_streaming_stopped(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_audio_capturing_started(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_audio_capturing_stopped(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_probe_session_profile(G2HWATCH handle, int channel, const G2PROBE_SESSION_PROFILE& probe) {}
};

//////////////////////////////////////////////////////////////////////////

int _tmain(int argc, _TCHAR* argv[])
{
    boost::program_options::options_description options_desc("app_g2_watch_image_saver");
    options_desc.add_options()
        ("help,h", "display current help message")
        ("address,a", boost::program_options::wvalue<std::wstring>(), "server(device) ip address")
        ("port,p", boost::program_options::wvalue<int>(), "server(device) port, default 8016")
        ("user", boost::program_options::wvalue<std::wstring>(), "user account id")
        ("password", boost::program_options::wvalue<std::wstring>(), "user account password, default no password")
        ("camera", boost::program_options::wvalue<int>(), "camera channel(or number) of device, default 0")
        ("stream", boost::program_options::wvalue<int>(), "stream number of camera, default 0")
        ("filename,f", boost::program_options::wvalue<std::wstring>(), "image file name (jpg, png, bmp)")
        ("quality,q", boost::program_options::wvalue<int>(), "image quality, default 100")
        ("timeout,t", boost::program_options::wvalue<int>(), "timeout(seconds) per operation, default is 120 seconds")
        ("retry,r", boost::program_options::wvalue<int>(), "retry count, default 5")
        ;
    boost::program_options::variables_map options;
    try {
        boost::program_options::store(boost::program_options::wcommand_line_parser(__argc, __wargv).options(options_desc).run(), options);
        boost::program_options::notify(options);
    }
    catch (const std::exception& e) {
        std::cout << "program_options::error::" << e.what() << std::endl;
        options.clear();
    }
    catch (...) {
        options.clear();
    }

    G2NETWORK_INFO ni = { 0 };
    int camera = 0;
    int stream = 0;
    std::wstring filename = L"";
    int quality = 100;
    int retry = 5;
    int timeout = 120;
    bool need_help = false;

    try {
        if (options.empty()) {
            need_help = true;
        }
        else {
            if (options.count("address")) {
                std::wstring a = options["address"].as<std::wstring>();
                boost::trim(a);
                if (a.empty()) {
                    need_help = true;
                }
                else {
                    ni._address_type = G2NETWORK_INFO::ADDRESS_TYPE_IPV4;
                    swprintf(ni._address, sizeof(ni._address) / sizeof(ni._address[0]), L"%s", a.c_str());
                }
            }
            else {
                need_help = true;
            }
            if (options.count("port")) {
                ni._port[G2NETWORK_INFO::WATCH_PORT] = options["port"].as<int>();
                if (ni._port[G2NETWORK_INFO::WATCH_PORT] == 0) {
                    need_help = true;
                }
            }
            else {
                ni._port[G2NETWORK_INFO::WATCH_PORT] = 8016;
            }
            if (options.count("user")) {
                std::wstring a = options["user"].as<std::wstring>();
                boost::trim(a);
                if (a.empty()) {
                    need_help = true;
                }
                else {
                    swprintf(ni._user_id, sizeof(ni._user_id) / sizeof(ni._user_id[0]), L"%s", a.c_str());
                }
            }
            else {
                need_help = true;
            }
            if (options.count("filename")) {
                filename = options["filename"].as<std::wstring>();
                boost::trim(filename);
                if (filename.empty()) {
                    need_help = true;
                }
            }
            else {
                need_help = true;
            }
        }
        if (options.count("help") || need_help) {
            std::cout << std::endl;
            std::cout << options_desc << std::endl;
            std::cout << "sample: tester_cpp_app_g2_watch_image_saver --address \"127.0.0.1\" --port 8016 --user \"admin\" --password \"\" --camera 0 --stream 0 --filename \"image.jpg\"" << std::endl;
            return need_help ? ErrorCode::ERROR_INVALID_ARGUMENT : ErrorCode::ERROR_NO;
        }
        if (options.count("password")) {
            std::wstring a = options["password"].as<std::wstring>();
            boost::trim(a);
            swprintf(ni._password, sizeof(ni._password) / sizeof(ni._password[0]), L"%s", a.c_str());
        }
        if (options.count("camera")) {
            camera = options["camera"].as<int>();
        }
        if (options.count("stream")) {
            stream = options["stream"].as<int>();
        }
        if (options.count("quality")) {
            quality = options["quality"].as<int>();
        }
        if (options.count("timeout")) {
            timeout = options["timeout"].as<int>();
        }
        if (options.count("retry")) {
            retry = options["retry"].as<int>();
        }
    }
    catch (const boost::exception& e) {
        std::cout << "error: " << boost::diagnostic_information(e) << std::endl;
        return ErrorCode::ERROR_INVALID_ARGUMENT;
    }
    catch (const std::exception& e) {
        std::cout << "error: " << e.what() << std::endl;
        return ErrorCode::ERROR_INVALID_ARGUMENT;
    }
    catch (...) {
        std::cout << "error: parse options.." << std::endl;
        return ErrorCode::ERROR_INVALID_ARGUMENT;
    }

    //////////////////////////////////////////////////////////////////////

    GdiplusStartupInput input;
    ULONG_PTR token;
    GdiplusStartup(&token, &input, NULL);

    g2_main_app_initialize(G2LANGUAGE_ID::ENGLISH);
    g2_main_verbose_set_level(G2MAIN_VERBOSE::LEVEL_ERROR);

    client::g2watch adaptor;
    adaptorFixture fixture(&adaptor);
    adaptor.startup(2, NULL);
    adaptor.set_listener(&fixture);

    fixture.options().ni = ni;
    fixture.options().streams.insert(std::make_pair(camera, stream));
    fixture.options().quality = quality;
    fixture.options().timeout = timeout;
    fixture.options().filename = filename;

    do {
        if (fixture.operation()) {
            break;
        }
    }
    while (--retry > 0 && fixture.is_continue());

    int ret = fixture.code();

    fixture.cleanup();
    adaptor.cleanup();

    g2_main_app_finalize();

    GdiplusShutdown(token);

    //////////////////////////////////////////////////////////////////////

    return ret;
}
