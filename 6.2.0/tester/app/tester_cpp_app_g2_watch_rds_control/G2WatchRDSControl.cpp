// G2WatchRDSControl.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <include/g2_foundation.h>
#include <include/g2_main.h>
#include <sampler/cpp/g2client_decoder.h>
#include <sampler/cpp/g2client_watch.h>
#include <sampler/cpp/g2client_watch_listener.h>
#include <sampler/cpp/utility/g2lock.h>
#include <sampler/cpp/utility/g2looper.h>
#include <SDL/include/SDL.h>
#include <SDL/include/SDL_syswm.h>
#include <boost/program_options.hpp>
#include <boost/thread/condition_variable.hpp>
#include <iostream>

#pragma comment(lib, "SDL2main.lib")
#pragma comment(lib, "SDL2.lib")

///////////////////////////////////////////////////////////////////////////////

inline void sleep(unsigned int msec = 0)
{
    boost::this_thread::sleep(boost::posix_time::milliseconds(msec));
}

///////////////////////////////////////////////////////////////////////////////

class SDLScreen : private boost::noncopyable
{
public:
    struct OPTIONS {
        OPTIONS() : title(""), fullscreen(false), width(960), height(540) {}
        std::string title;
        bool fullscreen;
        int width;
        int height;
    };
public:
    SDLScreen()
        : _window(NULL)
        , _renderer(NULL)
        , _surface(NULL)
        , _options()
    {
        SDL_Init(SDL_INIT_VIDEO);
        SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
        memset(&_wmInfo, 0, sizeof(_wmInfo));
        SDL_VERSION(&_wmInfo.version);
    }
    ~SDLScreen()
    {
        cleanup();
        SDL_Quit();
    }
public:
    const OPTIONS& options() const { return _options; }
          OPTIONS& options() { return _options; }
    bool valid() const { return _window != NULL && _renderer != NULL && _surface != NULL; }
    G2HWND safeHandle() { return _wmInfo.info.win.window; }
private:
    SDL_Window* _window;
    SDL_Renderer* _renderer;
    SDL_Texture* _surface;
    SDL_SysWMinfo _wmInfo;
    OPTIONS _options;
public:
    bool startup()
    {
        try {
            unsigned int flags = SDL_WINDOW_INPUT_FOCUS | SDL_WINDOW_SHOWN;
            if (_options.fullscreen) {
                flags |= SDL_WINDOW_FULLSCREEN;
            }
            _window = SDL_CreateWindow(_options.title.c_str(), SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, _options.width, _options.height, flags);
            if (_window == NULL) { throw; }
            SDL_GetWindowWMInfo(_window, &_wmInfo);
            _renderer = SDL_CreateRenderer(_window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
            if (_renderer == NULL) { throw; }
            SDL_SetRenderDrawColor(_renderer, 0, 0, 0, 255);
            SDL_RenderClear(_renderer);
            SDL_RenderPresent(_renderer);
            _surface = SDL_CreateTexture(_renderer, SDL_PIXELFORMAT_YV12, SDL_TEXTUREACCESS_STATIC, 1920, 1080);
            if (_surface == NULL) { throw; }
            SDL_EventState(SDL_SYSWMEVENT, SDL_IGNORE);
            SDL_EventState(SDL_USEREVENT, SDL_IGNORE);
            if (_options.fullscreen) {
                SDL_GetWindowSize(_window, &_options.width, &_options.height);
            }
            return true;
        }
        catch (...) {
            std::wcout << SDL_GetError() << std::endl;
        }
        cleanup();
        return false;
    }
    void cleanup()
    {
        if (_surface) {
            SDL_DestroyTexture(_surface);
            _surface = NULL;
        }
        if (_renderer) {
            SDL_DestroyRenderer(_renderer);
            _renderer = NULL;
        }
        if (_window) {
            SDL_DestroyWindow(_window);
            _window = NULL;
        }
    }
    void display(unsigned char* ptr, int width, int height)
    {
        if (valid() != true || ptr == NULL) {
            return;
        }
        try {
            SDL_Rect rect = { 0 };
            if (SDL_QueryTexture(_surface, NULL, NULL, &rect.w, &rect.h) < 0) { throw; }
            if (rect.w != width || rect.h != height) {
                SDL_RenderClear(_renderer);
                SDL_DestroyTexture(_surface);
                _surface = SDL_CreateTexture(_renderer, SDL_PIXELFORMAT_YV12, SDL_TEXTUREACCESS_STATIC, width, height);
                SDL_RenderSetLogicalSize(_renderer, width, height);
            }
            unsigned char* YV12[3] = { 0 };
            YV12[0] = ptr;
            YV12[1] = ptr + width * height;
            YV12[2] = YV12[1] + (width * height >> 2);
            if (SDL_UpdateYUVTexture(_surface, NULL, YV12[0], width, YV12[2], width >> 1, YV12[1], width >> 1) < 0) { throw; }
            if (SDL_RenderCopy(_renderer, _surface, NULL, NULL) < 0) { throw; }
            SDL_RenderPresent(_renderer);
        }
        catch (...) {
            std::wcout << SDL_GetError() << std::endl;
        }
    }
    bool pumpEvents(SDL_Event* e, unsigned int minType = SDL_FIRSTEVENT, unsigned int maxType = SDL_LASTEVENT, bool remove = true)
    {
        SDL_PumpEvents();
        return SDL_PeepEvents(e, 1, (remove ? SDL_GETEVENT : SDL_PEEKEVENT), minType, maxType) != -1;
    }
    bool pumpMessage(MSG* msg, bool remove = true)
    {
        if (PeekMessage(msg, safeHandle(), 0, 0, (remove ? PM_REMOVE : PM_NOREMOVE))) {
            TranslateMessage(msg);
            DispatchMessage(msg);
            return true;
        }
        return false;
    }
};

class AdaptorFixture : public client::g2watch_listener
{
public:
    struct OPTIONS {
        OPTIONS() : ni(), camera(-1), interval(40)
        {
            memset(&ni, 0, sizeof(ni));
            ni._address_type = G2NETWORK_INFO::ADDRESS_TYPE_IPV4;
        }
        G2NETWORK_INFO ni;
        int camera;
        int interval;
    };
public:
    AdaptorFixture()
        : _options()
        , _adaptor()
        , _decoder()
        , _screen(NULL)
        , _looper()
        , _channel(-1)
        , _countCamera(0)
        , _supportRDS(false)
        , _supportKeyboard(false)
        , _supportMouse(false)
        , _keyList()
        , _mouseList()
        , _bufDecode()
        , _bufFilter()
        , _cs()
        , _sendCs()
        , _mutex()
        , _cond()
    {
        _looper.create(this, &AdaptorFixture::proc, L"AdaptorFixture::proc");
    }
    ~AdaptorFixture()
    {
        cleanup();
        _looper.quit();
        _looper.join();
    }
public:
    const OPTIONS& options() const { return _options; }
          OPTIONS& options() { return _options; }
    bool valid() const { return _channel >= 0; }
public:
    typedef std::vector<unsigned char>                      bufType;
    typedef std::vector<G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD> keyList;
    typedef std::vector<G2LIVE_RDS_REMOTE_CONTROL_MOUSE>    mouseList;
    typedef g2::looper_<AdaptorFixture>                     looperType;
    typedef g2::scoped_sectionlock_<g2::critical_section>   scopedSection;
protected:
    OPTIONS _options;
    client::g2watch _adaptor;
    client::g2decoder _decoder;
    SDLScreen* _screen;
    looperType _looper;
    int _channel;
    int _countCamera;
    bool _supportRDS;
    bool _supportKeyboard;
    bool _supportMouse;
    keyList _keyList;
    mouseList _mouseList;
    bufType _bufDecode;
    bufType _bufFilter;
    g2::critical_section _cs;
    g2::critical_section _sendCs;
    boost::mutex _mutex;
    boost::condition_variable_any _cond;
public:
    bool supportRDS() const { return _supportRDS; }
    bool supportKeyboard() const { return _supportKeyboard; }
    bool supportMouse() const { return _supportMouse; }
public:
    void startup(SDLScreen* screen)
    {
        scopedSection section(_cs);
        _screen = screen;
        _adaptor.startup(2, NULL);
        _adaptor.set_listener(this);
        _decoder.startup(1);
    }
    void cleanup()
    {
        disconnect();
        scopedSection section(_cs);
        _adaptor.cleanup();
        _decoder.cleanup();
    }
    bool connect()
    {
        scopedSection section(_cs);
        bool res = false;
        if (_channel >= 0 && _adaptor.is_connected(_channel)) {
            return true;
        }
        _channel = _adaptor.connect_ras(options().ni);
        if (_channel >= 0) {
            _cs.unlock();
            for ( ; _adaptor.is_connecting(_channel); ) {
                sleep(1);
            }
            _cs.lock();
            res = _adaptor.is_connected(_channel);
        }
        if (!res) {
            _channel = -1;
            std::wcout << L"connect failed.." << std::endl;
        }
        return res;
    }
    void disconnect()
    {
        int channel = _channel;
        if (_adaptor.is_disconnectable(channel)) {
            scopedSection section(_cs);
            _adaptor.disconnect(channel);
            section.free();
            for ( ; _adaptor.is_disconnecting(channel); ) {
                sleep(1);
            }
        }
    }
    void enableRDSControl(bool enable)
    {
        G2LIVE_RDS_REMOTE_CONTROL_REQUEST req;
        if (enable) {
            req._type = G2LIVE_RDS_REMOTE_CONTROL_REQUEST::ENTER;
        }
        else {
            req._type = G2LIVE_RDS_REMOTE_CONTROL_REQUEST::LEAVE;
        }
        _adaptor.send_rds_control_request(_channel, options().camera, &req);
    }
    void pushRDSControlMouse(const G2LIVE_RDS_REMOTE_CONTROL_MOUSE& info)
    {
        scopedSection section(_sendCs);
        _mouseList.push_back(info);
    }
    void pushRDSControlKeyboard(const G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD& info)
    {
        scopedSection section(_sendCs);
        _keyList.push_back(info);
    }
    void sendRDSControlMouse(G2LIVE_RDS_REMOTE_CONTROL_MOUSE& info)
    {
        _adaptor.send_rds_control_mouse(_channel, options().camera, &info);
    }
    void sendRDSControlKeyboard(G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD& info)
    {
        _adaptor.send_rds_control_keyboard(_channel, options().camera, &info);
    }
    void sendRDSControls()
    {
        keyList ks;
        mouseList ms;
        {
            scopedSection section(_sendCs);
            ks.swap(_keyList);
            ms.swap(_mouseList);
        }
        if (ks.empty() != true) {
            G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD_LIST list;
            list._list = &ks[0];
            list._len = static_cast<unsigned int>(ks.size());
            _adaptor.send_rds_control_keyboard_list(_channel, options().camera, &list);
        }
        if (ms.empty() != true) {
            G2LIVE_RDS_REMOTE_CONTROL_MOUSE_LIST list;
            list._list = &ms[0];
            list._len = static_cast<unsigned int>(ms.size());
            _adaptor.send_rds_control_mouse_list(_channel, options().camera, &list);
        }
    }
    void videoPlay(const G2FRAME& frame)
    {
        G2SIZE res = { SDL_max(720, frame._width), SDL_max(576, frame._height) };
        size_t bufLen = res.cx * res.cy * 2;
        if (_bufDecode.size() < bufLen) {
            _bufDecode.resize(bufLen);
            _bufFilter.resize(bufLen);
        }
        G2DECODER_VIDEO_PARAM param = { 0 };
        param._frame = &frame;
        param._format = G2DECODER_VIDEO_PIX_FORMAT::YV12;
        param._buf_decompress = &_bufDecode[0];
        param._buf_filter = &_bufFilter[0];
        param._buf_decompress_len = static_cast<unsigned int>(_bufDecode.size());
        param._buf_filter_len = static_cast<unsigned int>(_bufFilter.size());
        param._decoder_id = 0;
        param._threads = 0;
        bool ret = _decoder.decompress(param);
        if (ret != false &&
            param._result._result == G2DECODER_VIDEO_RESULT::SUCCESS &&
            frame._extra._display) {
            if (_screen) {
                _screen->display(&_bufDecode[0], param._result._width, param._result._height);
            }
        }
    }
    void G2CALLBACK proc()
    {
        while (valid()) {
            DWORD tick = GetTickCount();
            if (_adaptor.is_connected(_channel)) {
                sendRDSControls();
            }
            int elapsed = GetTickCount() - tick;
            if (elapsed < options().interval) {
                boost::unique_lock<boost::mutex> lock(_mutex);
                _cond.timed_wait(lock, boost::posix_time::milliseconds(options().interval - elapsed));
            }
        }
    }
    void hookMouse(MSG& msg)
    {
        if (msg.message < WM_MOUSEFIRST ||
            msg.message > WM_MOUSELAST) {
            return;
        }
        ScreenToClient(_screen->safeHandle(), &msg.pt);
        G2LIVE_RDS_REMOTE_CONTROL_MOUSE info = { 0 };
        info._position.x = (float)msg.pt.x / _screen->options().width;
        info._position.y = (float)msg.pt.y / _screen->options().height;
        info._stamp = msg.time;
        if (msg.message == WM_MOUSEMOVE) {
            info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_MOVE;
            if (GetKeyState(VK_LBUTTON) & 0x8000) {
                info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_LEFTDOWN;
            }
            if (GetKeyState(VK_RBUTTON) & 0x8000) {
                info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_RIGHTDOWN;
            }
            if (GetKeyState(VK_XBUTTON1) & 0x8000) {
                info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_XDOWN;
            }
        }
        else if (msg.message == WM_LBUTTONDOWN || msg.message == WM_NCLBUTTONDOWN) {
            info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_LEFTDOWN;
        }
        else if (msg.message == WM_LBUTTONUP || msg.message == WM_NCLBUTTONUP) {
            info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_LEFTUP;
        }
        else if (msg.message == WM_RBUTTONDOWN || msg.message == WM_NCRBUTTONDOWN) {
            info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_RIGHTDOWN;
        }
        else if (msg.message == WM_RBUTTONUP || msg.message == WM_NCRBUTTONUP) {
            info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_RIGHTUP;
        }
        else if (msg.message == WM_XBUTTONDOWN || msg.message == WM_NCXBUTTONDOWN) {
            if (GET_XBUTTON_WPARAM(msg.wParam) == XBUTTON1) {
                info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_XDOWN;
            }
        }
        else if (msg.message == WM_XBUTTONUP || msg.message == WM_NCXBUTTONUP) {
            if (GET_XBUTTON_WPARAM(msg.wParam) == XBUTTON1) {
                info._mouse_event |= G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_XUP;
            }
        }
        else if (msg.message == WM_MOUSEWHEEL) {
            info._mouse_event = G2LIVE_RDS_REMOTE_CONTROL_MOUSE::MOUSE_EVENT_WHEEL;
            info._wheel = (signed char)GET_WHEEL_DELTA_WPARAM(msg.wParam);
        }
        if (info._mouse_event) {
            pushRDSControlMouse(info);
        }
    }
    void hookKey(MSG& msg)
    {
        if (msg.message != WM_KEYDOWN    &&
            msg.message != WM_KEYUP      &&
            msg.message != WM_SYSKEYDOWN &&
            msg.message != WM_SYSKEYUP) {
            return;
        }
        struct keyInfo {
            unsigned repeatCount :16;
            unsigned scanCode    :8;
            unsigned extended    :1;
            unsigned reserved    :4;
            unsigned alt         :1;
            unsigned prevPressed :1;
            unsigned notPressed  :1;
        };
        static int shift = 0;
        static int control = 0;
        keyInfo* ki = (keyInfo*)(&msg.lParam);
        G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD info = { 0 };
        info._stamp = msg.time;
        info._scan_code = ki->scanCode;
        if (msg.wParam == VK_SHIFT) {
            if (ki->notPressed != true) {
                shift = (GetKeyState(VK_LSHIFT) < 0) ? VK_LSHIFT : VK_RSHIFT;
            }
            info._vk_code = shift;
        }
        else if (msg.wParam == VK_CONTROL) {
            if (ki->notPressed != true) {
                control = (GetKeyState(VK_LCONTROL) < 0) ? VK_LCONTROL : VK_RCONTROL;
            }
            info._vk_code = control;
        }
        else {
            info._vk_code = static_cast<unsigned int>(msg.wParam);
        }
        if (ki->notPressed) {
            info._flags |= G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD::UP;
        }
        if (ki->extended) {
            info._flags |= G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD::EXTENDED;
        }
        if (ki->alt) {
            info._flags |= G2LIVE_RDS_REMOTE_CONTROL_KEYBOARD::ALTDOWN;
        }
        pushRDSControlKeyboard(info);
    }
public:
    virtual void on_g2watch_connected(G2HWATCH handle, int channel)
    {
        std::wcout << L"connected(" << channel << L")" << std::endl;
        try {
            scopedSection section(_cs);
            G2_PRODUCT_INFO pi;
            if (_adaptor.get_product_info(channel, pi)) {
                _countCamera = pi.device.count_camera;
                if (_countCamera <= options().camera) {
                    throw std::exception("invalid camera number");
                }
                if (pi.ip_camera.is) {
                    if (pi.ip_camera.rds) {
                        std::wcout << L"rds on (ip camera)" << std::endl;
                        G2LIVE_RDS_REMOTE_FUNCTIONS func;
                        if (_adaptor.get_rds_remote_control_supported_funtions(channel, options().camera, &func)) {
                            _supportKeyboard = (func._function & G2LIVE_RDS_REMOTE_FUNCTIONS::KEYBOARD) != 0;
                            _supportMouse = (func._function & G2LIVE_RDS_REMOTE_FUNCTIONS::MOUSE) != 0;
                        }
                        _supportRDS = true;
                    }
                    else {
                        throw std::exception("not support rds");
                    }
                }
            }
            else {
                throw std::exception("failed get product info");
            }
            std::set<int> cameras;
            cameras.insert(options().camera);
            _adaptor.set_camera_list(channel, cameras, false);
            if (_supportRDS) {
                enableRDSControl(true);
            }
            _looper.run(true);
            return;
        }
        catch (const std::exception& ex) {
            std::wcout << L"error: " << ex.what() << std::endl;
        }
        _adaptor.disconnect(channel);
    }
    virtual void on_g2watch_disconnected(G2HWATCH handle, int channel, G2DISCONNECT_REASON::TYPE reason)
    {
        scopedSection section(_cs);
        G2STRING_128 s = { 0 };
        g2_get_string_disconnect_reason(reason, &s);
        if (s._len) {
            std::wcout << L"disconnected(" << channel << L")::reason(" << reason << L") " << s._string << std::endl;
        }
        _channel = -1;
        _cond.notify_all();
    }
    virtual void on_g2watch_receive_frame_data(G2HWATCH handle, int channel, const G2FRAME& frame)
    {
        videoPlay(frame);
    }
    virtual void on_g2watch_receive_event(G2HWATCH handle, int channel, const G2EVENT_INFO& ei) {}
    virtual void on_g2watch_receive_device_status(G2HWATCH handle, int channel, const G2DEVICE_STATUS& status) {}
    virtual void on_g2watch_receive_ptz_preset(G2HWATCH handle, int channel, int camera, const G2LIVE_PTZ_PRESET& preset) {}
    virtual void on_g2watch_receive_ptz_menu(G2HWATCH handle, int channel, int camera, const G2LIVE_PTZ_MENU& menu) {}
    virtual void on_g2watch_receive_camera_title_idr(G2HWATCH handle, int channel, int camera, const std::wstring& title) {}
    virtual void on_g2watch_receive_text_in(G2HWATCH handle, int channel, const G2TEXT_IN& data) {}
    virtual void on_g2watch_receive_network_camera_information(G2HWATCH handle, int channel)
    {
        if (_supportRDS != true) {
            if (_adaptor.is_rds(channel, options().camera)) {
                std::wcout << L"rds on (camera: " << options().camera << L")" << std::endl;
                G2LIVE_RDS_REMOTE_FUNCTIONS func;
                if (_adaptor.get_rds_remote_control_supported_funtions(channel, options().camera, &func)) {
                    _supportKeyboard = (func._function & G2LIVE_RDS_REMOTE_FUNCTIONS::KEYBOARD) != 0;
                    _supportMouse = (func._function & G2LIVE_RDS_REMOTE_FUNCTIONS::MOUSE) != 0;
                }
                _supportRDS = true;
            }
            else {
                for (int i = 0; i < _countCamera; ++i) {
                    bool is_rds = _adaptor.is_rds(channel, i);
                    std::wcout << L"camera " << i << (is_rds ? L" is support rds" : L" is not support rds") << std::endl;
                }
                _adaptor.disconnect(channel);
            }
        }
    }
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
    virtual void on_g2watch_receive_rds_remote_control(G2HWATCH handle, int channel, const G2LIVE_RDS_REMOTE_CONTROL_RESPONSE& resp)
    {
        std::wcout << L"receive rds remote control"
                   << L": result(" << resp._result << L")"
                   << L", function(" << resp._function << L")"
                   << L", type(" << resp._type << L")"
                   << L", camera(" << resp._camera << L")"
                   << std::endl;
    }
    virtual void on_g2watch_audio_streaming_started(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_audio_streaming_stopped(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_audio_capturing_started(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_audio_capturing_stopped(G2HWATCH handle, int channel, int camera) {}
    virtual void on_g2watch_probe_session_profile(G2HWATCH handle, int channel, const G2PROBE_SESSION_PROFILE& probe) {}
};

//////////////////////////////////////////////////////////////////////////

int _tmain(int argc, _TCHAR* argv[])
{
    boost::program_options::options_description options_desc("app_g2_watch_rds_control");
    options_desc.add_options()
        ("help,h",                                                      "display current help message")
        ("address,a",   boost::program_options::wvalue<std::wstring>(), "server(device) address ip:port")
        ("user",        boost::program_options::wvalue<std::wstring>(), "user account id")
        ("password",    boost::program_options::wvalue<std::wstring>(), "user account password")
        ("camera",      boost::program_options::wvalue<int>(),          "camera channel(or number) of device")
        ("interval",    boost::program_options::wvalue<int>(),          "send event interval(msec), default 40 msec")
        ("width",       boost::program_options::wvalue<int>(),          "screen width")
        ("height",      boost::program_options::wvalue<int>(),          "screen height")
        ("fullscreen",                                                  "use fullscreen")
        ;
    boost::program_options::variables_map options;
    try {
        boost::program_options::store(boost::program_options::wcommand_line_parser(__argc, __wargv).options(options_desc).run(), options);
        boost::program_options::notify(options);
    }
    catch (const std::exception& e) {
        std::wcout << L"program_options::error::" << e.what() << std::endl;
        options.clear();
    }
    catch (...) {
        options.clear();
    }

    G2NETWORK_INFO ni = { 0 };
    int camera = 0;
    int interval = 40;
    int width = 960;
    int height = 540;
    bool fullscreen = false;
    bool need_help = false;

    if (options.empty()) need_help = true;
    if (options.count("address")) {
        std::wstring a = options["address"].as<std::wstring>();
        size_t pos = a.find(L':');
        if (pos == std::wstring::npos) {
            need_help = true;
        }
        else {
            ni._address_type = G2NETWORK_INFO::ADDRESS_TYPE_IPV4;
            swprintf(ni._address, sizeof(ni._address) / sizeof(ni._address[0]), L"%s", a.substr(0, pos).c_str());
            if (pos < a.length()) {
                try {
                    ni._port[G2NETWORK_INFO::WATCH_PORT] = boost::lexical_cast<unsigned short>(a.substr(pos + 1));
                }
                catch (boost::bad_lexical_cast&) {}
                catch (...) {}
            }
            if (ni._port[G2NETWORK_INFO::WATCH_PORT] == 0) {
                need_help = true;
            }
        }
    }
    else {
        need_help = true;
    }
    if (options.count("help") || need_help) {
        std::cout << std::endl;
        std::cout << options_desc << std::endl;
        std::wcout << L"sample: tester_cpp_app_g2_watch_rds_control --address \"127.0.0.1:8016\" --user \"admin\" --password \"\" --camera 0 --width 960 --height 540 --fullscreen" << std::endl;
        return 0;
    }
    if (options.count("user")) {
        std::wstring a = options["user"].as<std::wstring>();
        swprintf(ni._user_id, sizeof(ni._user_id) / sizeof(ni._user_id[0]), L"%s", a.c_str());
    }
    if (options.count("password")) {
        std::wstring a = options["password"].as<std::wstring>();
        swprintf(ni._password, sizeof(ni._password) / sizeof(ni._password[0]), L"%s", a.c_str());
    }
    if (options.count("camera")) {
        camera = options["camera"].as<int>();
    }
    if (options.count("width")) {
        width = options["width"].as<int>();
    }
    if (options.count("height")) {
        height = options["height"].as<int>();
    }
    if (options.count("fullscreen")) {
        fullscreen = true;
    }
    if (options.count("interval")) {
        interval = options["interval"].as<int>();
    }

    //////////////////////////////////////////////////////////////////////

    g2_main_app_initialize(G2LANGUAGE_ID::ENGLISH);
    g2_main_verbose_set_level(G2MAIN_VERBOSE::LEVEL_ERROR);

    SDLScreen screen;
    screen.options().title = "tester_cpp_app_g2_watch_rds_control";
    screen.options().fullscreen = fullscreen;
    screen.options().width = width;
    screen.options().height = height;
    screen.startup();

    AdaptorFixture fixture;
    fixture.options().ni = ni;
    fixture.options().camera = camera;
    fixture.options().interval = interval;
    fixture.startup(&screen);
    if (fixture.connect()) {
        while (fixture.valid()) {
            MSG msg;
            if (screen.pumpMessage(&msg, false)) {
                fixture.hookMouse(msg);
                fixture.hookKey(msg);
            }
            SDL_Event evt;
            if (screen.pumpEvents(&evt, SDL_QUIT, SDL_QUIT)) {
                if (evt.type == SDL_QUIT) {
                    break;
                }
            }
        }
    }
    fixture.cleanup();
    screen.cleanup();

    g2_main_app_finalize();

    //////////////////////////////////////////////////////////////////////

    return 0;
}
