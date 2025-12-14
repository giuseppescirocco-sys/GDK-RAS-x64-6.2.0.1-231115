// tester_app_textin_clip_saver.cpp : Defines the entry point for the console application.
//

#include "stdafx.h"
#include <include/g2_foundation.h>
#include <include/g2_main.h>
#include <sampler/cpp/g2client_decoder.h>
#include <sampler/cpp/g2client_search_g2.h>
#include <sampler/cpp/g2client_search_g2_listener.h>
#include <sampler/cpp/g2client_search_g2_listener_saver.h>
#include <sampler/cpp/utility/g2lock.h>
#include <sampler/cpp/utility/g2looper.h>
#include <boost/algorithm/string/replace.hpp>
#include <boost/algorithm/string/trim.hpp>
#include <boost/lexical_cast.hpp>
#include <boost/program_options.hpp>
#include <boost/tokenizer.hpp>
#include <boost/thread/condition_variable.hpp>
#include <fstream>
#include <iomanip>
#include <iosfwd>
#include <iostream>
#include <limits>

using namespace client;

///////////////////////////////////////////////////////////////////////////////

inline void sleep(unsigned int msec = 0)
{
    boost::this_thread::sleep(boost::posix_time::milliseconds(msec));
}

///////////////////////////////////////////////////////////////////////////////

bool g_verbose = false;
bool g_longtime = false;

///////////////////////////////////////////////////////////////////////////////

class FileSaver
{
public:
    FileSaver()
        : _ofs()
        , _filename(L"")
    {
    }
    ~FileSaver()
    {
        close();
    }
private:
    std::ofstream _ofs;
    std::wstring _filename;
public:
    const std::wstring& name()
    {
        return _filename;
    }
    bool isExist(const std::wstring& filename)
    {
        return ((filename.empty() != true) && std::ifstream(filename.c_str()).good());
    }
    bool open(const std::wstring& filename, bool replace)
    {
        if (filename.empty()) {
            return false;
        }
        else {
            close();
        }
        int mode = std::ios_base::out | std::ios_base::binary;
        if (replace) {
            mode |= std::ios_base::trunc;
        }
        else if (isExist(filename)) {
            return false;
        }
        _filename = filename;
        _ofs.open(_filename.c_str(), mode);
        return true;
    }
    void write(unsigned __int64 offset, unsigned int size, const unsigned char* data)
    {
        if (_ofs.is_open()) {
            _ofs.seekp(static_cast<std::streamoff>(offset));
            _ofs.write(reinterpret_cast<const char*>(data), size);
        }
    }
    void close()
    {
        if (_ofs.is_open()) {
            _ofs.close();
        }
        _filename.clear();
    }
    void remove()
    {
        close();
        if (isExist(_filename)) {
            DeleteFile(_filename.c_str());
        }
    }
};

class ClipSaver : public g2search_g2_listener_saver
{
public:
    ClipSaver()
        : _adaptor(NULL)
        , _file()
        , _cameras()
    {
        reset();
    }
    ~ClipSaver()
    {
        cleanup();
    }
private:
    g2search_g2* _adaptor;
    FileSaver _file;
    std::wstring _filename;
    int _channel;
    G2TIME _begin;
    G2TIME _end;
    int _segment;
    std::set<int> _cameras;
    bool _replace;
    bool _finished;
    bool _disconnected;
    bool _completed;
    bool _requestSize;
    bool _requestCancel;
    int _progress;
public:
    bool isFinished() const { return _finished; }
    bool isDisconnected() const { return _disconnected; }
    bool isCompleted() const { return _completed; }
    bool isRequestSize() const { return _requestSize; }
    bool isRequestCancel() const { return _requestCancel; }
protected:
    void reset()
    {
        _adaptor = NULL;
        _file.close();
        _filename = L"";
        _channel = -1;
        _segment = -1;
        _cameras.clear();
        _replace = true;
        _finished = false;
        _disconnected = false;
        _completed = false;
        _requestSize = false;
        _requestCancel = false;
        _progress = -1;
        g2_time_make_invalid(&_begin);
        g2_time_make_invalid(&_end);
    }
    unsigned __int64 getDiskFreeSpace()
    {
        std::wstring path(MAX_PATH, 0);
        GetCurrentDirectoryW(MAX_PATH, const_cast<wchar_t*>(path.c_str()));
        unsigned __int64 freeBytesAvailable = 0;
        unsigned __int64 totalNumberOfBytes = 0;
        unsigned __int64 totalNumberOfFreeBytes = 0;
        g2_disk_get_free_space(path.c_str(), &freeBytesAvailable, &totalNumberOfBytes, &totalNumberOfFreeBytes);
        return freeBytesAvailable;
    }
public:
    bool startup(g2search_g2& adaptor, std::wstring& filename, int channel, const G2TIME& begin, const G2TIME& end, int segment, const std::set<int>& cameras, bool replace)
    {
        if (adaptor.is_connected(channel) != true) {
            return false;
        }
        else {
            reset();
        }
        if (g_verbose) {
            std::cout << "request_scope_list: " << toStringLong(begin).c_str() << " ~ " << toStringLong(end).c_str() << std::endl;
        }
        _filename = filename;
        _channel = channel;
        _begin = begin;
        _end = end;
        _segment = segment;
        _cameras = cameras;
        _replace = replace;
        _adaptor = &adaptor;
        _adaptor->set_invoke_saver(channel, this);
        _adaptor->request_scope_list(channel, begin, end, cameras, G2PLAY_SCOPE_TYPE::CLIP_COPY);
        return true;
    }
    void cleanup()
    {
        if (_adaptor) {
            _adaptor->set_revoke_saver(_channel);
        }
        _adaptor = NULL;
        _channel = -1;
    }
    void requestSize()
    {
        if (_requestSize) {
            _requestSize = false;
            if (_adaptor) {
                _adaptor->request_clipcopy_size(_channel);
            }
        }
    }
    void requestCancel()
    {
        if (_requestCancel) {
            _requestCancel = false;
            _file.remove();
            if (_adaptor) {
                _adaptor->request_clipcopy_cancel(_channel);
            }
        }
        _finished = true;
    }
    std::wstring toString(const G2TIME& time)
    {
        int year, month, day, hour, min, sec, msec;
        if (g2_time_to_elements(&time, &year, &month, &day, &hour, &min, &sec, &msec)) {
            std::wostringstream oss;
            if (g_longtime) {
                oss << std::setfill(L'0') << std::setw(4) << year;
                oss << std::setfill(L'0') << std::setw(2) << month;
                oss << std::setfill(L'0') << std::setw(2) << day << L"-";
            }
            oss << std::setfill(L'0') << std::setw(2) << hour;
            oss << std::setfill(L'0') << std::setw(2) << min;
            oss << std::setfill(L'0') << std::setw(2) << sec;
            return oss.str();
        }
        return g_longtime ? L"00000000-000000" : L"000000";
    }
    std::string toStringLong(const G2TIME& time)
    {
        int year, month, day, hour, min, sec, msec;
        if (g2_time_to_elements(&time, &year, &month, &day, &hour, &min, &sec, &msec)) {
            std::ostringstream oss;
            oss << std::setfill('0') << std::setw(4) << year   << "-";
            oss << std::setfill('0') << std::setw(2) << month  << "-";
            oss << std::setfill('0') << std::setw(2) << day    << " ";
            oss << std::setfill('0') << std::setw(2) << hour   << ":";
            oss << std::setfill('0') << std::setw(2) << min    << ":";
            oss << std::setfill('0') << std::setw(2) << sec;
            return oss.str();
        }
        return "0000-00-00 00:00:00";
    }
    std::string toString(G2CLIPCOPY_JOB::TYPE type)
    {
        switch (type) {
    #define CASE_TYPE(x) \
            case G2CLIPCOPY_JOB::x : return #x;

            CASE_TYPE(READY)
            CASE_TYPE(MEASURE_SIZE)
            CASE_TYPE(FORMAT_STORAGE)
            CASE_TYPE(COPY_DATA)
            CASE_TYPE(COPY_PLAYER)
            CASE_TYPE(FINALIZE)
        }
        return "UNKNOWN";
    }
    std::wstring getFileName(const G2SCOPE& scope)
    {
        std::wstring temp = toString(scope._begin._time) + L"~" + toString(scope._end._time);
        std::wstring filename = (_filename.empty() ? L"" : _filename + L"_") + temp + L".exe";
        return filename;
    }
protected:
    virtual void on_g2search_g2_saver_connected(G2HSEARCH_G2 handle, int channel) {}
    virtual void on_g2search_g2_saver_disconnected(G2HSEARCH_G2 handle, int channel, G2DISCONNECT_REASON::TYPE reason)
    {
        if (g_verbose) {
            G2STRING_128 str;
            g2_get_string_disconnect_reason(reason, &str);
            std::wcout << L"on_g2search_g2_saver_disconnected: " << str._string << L" (" << reason << L")" << std::endl;
        }
        _disconnected = true;
    }
    virtual void on_g2search_g2_saver_receive_frame_data(G2HSEARCH_G2 handle, int channel, const G2FRAME& frame) {}
    virtual void on_g2search_g2_saver_receive_notify_out_of_scope(G2HSEARCH_G2 handle, int channel, G2PLAYER::OUT_OF_SCOPE::TYPE status) {}
    virtual void on_g2search_g2_saver_receive_notify_get_rollback_info(G2HSEARCH_G2 handle, int channel, const G2ROLLBACK_INFO& rbi) {}
    virtual void on_g2search_g2_saver_receive_notify_player_error(G2HSEARCH_G2 handle, int channel, G2PLAYER::PLAYER_ERROR::TYPE error) {}
    virtual void on_g2search_g2_saver_receive_scope_list(G2HSEARCH_G2 handle, int channel, const std::vector<G2SCOPE>& scopes, G2SEARCH_G2_SCOPE_TYPE::TYPE type)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_saver_receive_scope_list: scopes(" << scopes.size() << ")" << std::endl;
        }
        if (scopes.empty()) {
            _requestCancel = true;
            return;
        }
        G2SCOPE scope;
        g2_scope_make_invalid(&scope);
        if (scopes.size() == 1) {
            scope = scopes[0];
        }
        else {
            int size = static_cast<int>(scopes.size());
            for (int i = 0; i < size; ++i) {
                if (_segment == scopes[i]._begin._segment) {
                    scope = scopes[i];
                    break;
                }
            }
            if (g2_spot_is_valid(&scope._begin) != true ||
                g2_spot_is_valid(&scope._end)   != true) {
                _requestCancel = true;
                return;
            }
        }
        unsigned __int64 freeSpace = getDiskFreeSpace();
        const std::vector<int> orderedSet(_cameras.begin(), _cameras.end());
        bool slice = true;
        unsigned __int64 sliceSize = UINT_MAX;
        bool exludePlayer = false;
        _adaptor->request_clipcopy_text_in(channel, true);
        _adaptor->request_clipcopy_measure_size(channel, _cameras, scope, freeSpace, orderedSet, slice, sliceSize, exludePlayer, false);
        _adaptor->request_clipcopy_info(channel, _cameras);
    }
    virtual void on_g2search_g2_saver_receive_no_recorded_data(G2HSEARCH_G2 handle, int channel) {}
    virtual void on_g2search_g2_saver_receive_clipcopy_size(G2HSEARCH_G2 handle, int channel, G2CLIPCOPY_STATUS::TYPE status, const G2CLIPCOPY_SIZE_INFO& csi, unsigned int progress)
    {
        if (_progress != progress) {
            _progress = progress;
            if (g_verbose) {
                std::cout << "on_g2search_g2_saver_receive_clipcopy_size: " << progress << "%" << std::endl;
            }
        }
        if (status == G2CLIPCOPY_STATUS::NOT_ENOUGH_SPACE) {
            _requestCancel = true;
            return;
        }
        else if (status == G2CLIPCOPY_STATUS::NOT_COMPLETED) {
            _requestSize = true;
            return;
        }
        else if (status == G2CLIPCOPY_STATUS::PARTIAL_COPIABLE) {}
        else if (status == G2CLIPCOPY_STATUS::FULL_COPIABLE) {}
        else if (status == G2CLIPCOPY_STATUS::NO_RECORDED_DATA) {
            _requestCancel = true;
            return;
        }
        _adaptor->request_clipcopy_data(channel);
    }
    virtual void on_g2search_g2_saver_receive_clipcopy_data(G2HSEARCH_G2 handle, int channel, unsigned __int64 offset, unsigned int size, const unsigned char* data, unsigned int progress)
    {
        if (_progress != progress) {
            _progress = progress;
            if (g_verbose) {
                std::cout << "on_g2search_g2_saver_receive_clipcopy_data: " << progress << "%" << std::endl;
            }
        }
        _file.write(offset, size, data);
    }
    virtual void on_g2search_g2_saver_receive_clipcopy_set_password(G2HSEARCH_G2 handle, int channel, unsigned int result) {}
    virtual void on_g2search_g2_saver_receive_clipcopy_canceled(G2HSEARCH_G2 handle, int channel, G2CLIPCOPY_ERROR::TYPE error)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_saver_receive_clipcopy_canceled: error(" << error << ")" << std::endl;
        }
        _file.remove();
        _finished = true;
    }
    virtual void on_g2search_g2_saver_receive_clipcopy_job_started(G2HSEARCH_G2 handle, int channel, G2CLIPCOPY_JOB::TYPE job, unsigned int num, unsigned int total)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_saver_receive_clipcopy_job_started: job(" << toString(job).c_str() << "), num(" << num << "), total(" << total << ")" << std::endl;
        }
        if (job == G2CLIPCOPY_JOB::FORMAT_STORAGE) {
            G2CLIPCOPY_SIZE_INFO csi;
            if (_adaptor->get_clipcopy_size_info(channel, csi)) {
                if (num < csi._info_len) {
                    if (_file.open(getFileName(csi._info[num]._scope), _replace)) {
                        if (g_verbose) {
                            std::wcout << "on_g2search_g2_saver_receive_clipcopy_job_started: file.open(" << _file.name().c_str() << ")" << std::endl;
                        }
                    }
                    else {
                        _adaptor->request_clipcopy_cancel(channel);
                    }
                }
            }
        }
        else if (job == G2CLIPCOPY_JOB::MEASURE_SIZE) {
            _adaptor->request_clipcopy_size(channel);
        }
    }
    virtual void on_g2search_g2_saver_receive_clipcopy_job_finished(G2HSEARCH_G2 handle, int channel, G2CLIPCOPY_JOB::TYPE job, unsigned int num, unsigned int total)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_saver_receive_clipcopy_job_finished: job(" << toString(job).c_str() << "), num(" << num << "), total(" << total << ")" << std::endl;
        }
        if (job == G2CLIPCOPY_JOB::COPY_PLAYER) {
            _file.close();
        }
        else if (job == G2CLIPCOPY_JOB::FINALIZE) {
            if (num == total - 1) {
                _completed = true;
                _finished = true;
            }
        }
    }
    virtual void on_g2search_g2_saver_receive_clipcopy_section_begin(G2HSEARCH_G2 handle, int channel, unsigned int num, unsigned int total) {}
    virtual void on_g2search_g2_saver_receive_clipcopy_section_end(G2HSEARCH_G2 handle, int channel, unsigned int num, unsigned int total) {}
};

///////////////////////////////////////////////////////////////////////////////

class AdaptorFixture : public g2search_g2_listener
{
public:
    struct OPTIONS {
        OPTIONS()
            : ni()
            , camera(-1)
            , textin(-1)
            , unity(true)
            , filename(L"")
            , keyword(L"")
            , replace(true)
            , count(1)
        {
            memset(&ni, 0, sizeof(ni));
            ni._address_type = G2NETWORK_INFO::ADDRESS_TYPE_IPV4;
            g2_time_make_invalid(&begin);
            g2_time_make_invalid(&end);
        }
        G2NETWORK_INFO ni;
        int camera;
        int textin;
        bool unity;
        G2TIME begin;
        G2TIME end;
        std::wstring filename;
        std::wstring keyword;
        bool replace;
        int count;
    };
public:
    AdaptorFixture()
        : _options()
        , _adaptor()
        , _saver()
        , _channel(-1)
        , _status(STATUS_UNKNOWN)
        , _lastError(ERROR_STATUS_UNKNOWN)
        , _cs()
    {
        _adaptor.set_listener(this);
    }
    ~AdaptorFixture()
    {
    }
public:
    enum STATUS {
        STATUS_UNKNOWN                  = -1,
        STATUS_READY                    = 0,
        STATUS_INIT,
        STATUS_SEARCH_TEXTIN,
        STATUS_SEARCH_TEXTIN_NEXT,
        STATUS_CLIPCOPY,
        STATUS_DISCONNECT,
        STATUS_FINISH,
    };
    enum ERROR_STATUS {
        ERROR_STATUS_SAVE_CLIPCOPY      = -9,
        ERROR_STATUS_REQUEST_CLIPCOPY   = -8,
        ERROR_STATUS_STOP_TEXTIN        = -7,
        ERROR_STATUS_EMPTY_TEXTIN       = -6,
        ERROR_STATUS_SEARCH_TEXTIN      = -5,
        ERROR_STATUS_CONNECT_FAILED     = -4,
        ERROR_STATUS_INVALID_FILENAME   = -3,
        ERROR_STATUS_INVALID_KEYWORD    = -2,
        ERROR_STATUS_UNKNOWN            = -1,
        ERROR_STATUS_SUCCESS            = 0,
    };
    static std::string toErrorString(int error)
    {
        switch (error) {
    #define CASE_ERROR(x) case x: return #x;

            CASE_ERROR(ERROR_STATUS_SAVE_CLIPCOPY)
            CASE_ERROR(ERROR_STATUS_REQUEST_CLIPCOPY)
            CASE_ERROR(ERROR_STATUS_STOP_TEXTIN)
            CASE_ERROR(ERROR_STATUS_EMPTY_TEXTIN)
            CASE_ERROR(ERROR_STATUS_SEARCH_TEXTIN)
            CASE_ERROR(ERROR_STATUS_CONNECT_FAILED)
            CASE_ERROR(ERROR_STATUS_INVALID_FILENAME)
            CASE_ERROR(ERROR_STATUS_INVALID_KEYWORD)
            CASE_ERROR(ERROR_STATUS_SUCCESS)
        }
        return "ERROR_STATUS_UNKNOWN";
    }
public:
    const OPTIONS& options() const { return _options; }
          OPTIONS& options() { return _options; }
          int lastError() const { return _lastError; }
public:
    typedef g2::scoped_sectionlock_<g2::critical_section>   scopedSection;
protected:
    OPTIONS _options;
    g2search_g2 _adaptor;
    ClipSaver _saver;
    int _channel;
    int _status;
    std::vector<G2EVENT> _eventList;
    int _lastError;
    g2::critical_section _cs;
public:
    int operation()
    {
        if (options().filename.find_first_of(L"\\/:*?\"<>|") != std::string::npos) {
            _lastError = ERROR_STATUS_INVALID_FILENAME;
        }
        else if (options().keyword.empty()) {
            _lastError = ERROR_STATUS_INVALID_KEYWORD;
        }
        else {
            _status = STATUS_READY;
            _adaptor.startup(2);
            {
                scopedSection section(_cs);
                _channel = _adaptor.connect_ras(options().ni, options().unity);
                if (_channel < 0) {
                    _lastError = ERROR_STATUS_CONNECT_FAILED;
                }
            }
            while (_channel >= 0) {
                switch (_status) {
                    case STATUS_INIT:
                        if (requestTextIn()) {
                            _status = STATUS_SEARCH_TEXTIN;
                        }
                        else {
                            _lastError = ERROR_STATUS_SEARCH_TEXTIN;
                            _status = STATUS_DISCONNECT;
                        }
                        break;
                    case STATUS_SEARCH_TEXTIN_NEXT:
                        if (requestTextInNext()) {
                            _status = STATUS_SEARCH_TEXTIN;
                        }
                        else {
                            _lastError = ERROR_STATUS_SEARCH_TEXTIN;
                            _status = STATUS_DISCONNECT;
                        }
                        break;
                    case STATUS_CLIPCOPY:
                        if (processClipcopy()) {
                            _lastError = ERROR_STATUS_SUCCESS;
                        }
                        /*else if (_saver.isDisconnected()) {
                            _lastError = ERROR_STATUS_CONNECT_FAILED;
                        }*/
                        else {
                            _lastError = ERROR_STATUS_SAVE_CLIPCOPY;
                        }
                        _status = STATUS_DISCONNECT;
                        break;
                    case STATUS_DISCONNECT:
                        if (_channel >= 0) {
                            scopedSection section(_cs);
                            if (_channel >= 0) {
                                _adaptor.disconnect(_channel);
                            }
                        }
                        _status = STATUS_FINISH;
                        break;
                    case STATUS_READY:
                    case STATUS_SEARCH_TEXTIN:
                    case STATUS_FINISH:
                    default:
                        sleep(1);
                        break;
                }
            }
            scopedSection section(_cs);
            _adaptor.cleanup();
        }
        return lastError();
    }
    bool requestTextIn()
    {
        G2_PRODUCT_INFO pi;
        _adaptor.get_product_info(_channel, pi);

        G2SEARCH_G2_TEXT_IN_SEARCH_OPTIONS option = { 0 };
        _adaptor.get_option_query_text_in(_channel, option);

        G2STRING_128 name;
        if (options().keyword.empty()) {
            name._len = 0;
        }
        else {
            swprintf(name._string,   sizeof(name._string)  / sizeof(name._string[0]),  L"%s", options().keyword.c_str());
            name._len = static_cast<unsigned int>(options().keyword.length());
        }
        int count_text_in = pi.device.count_text_in;
        if (options().textin >= 0 &&
            options().textin < count_text_in) {
            option._channels._channels[0] = options().textin;
            option._channels._len = 1;
        }
        else {
            for (int i = 0; i < count_text_in; ++i) {
                option._channels._channels[i] = i;
            }
            option._channels._len = count_text_in;
        }
        option._condition[0]._combi_and = false;
        option._condition[0]._exp._name = name;
        option._condition[0]._exp._value._len = 0;
        option._condition[0]._exp._op = 0;
        option._condition[0]._exp._value_column = 0;
        option._condition[0]._exp._value_line = 0;
        option._condition_count = 1;
        option._case_sensitive = false;
        option._match_whole_word = false;
        option._scope._begin._segment = 0;
        option._scope._begin._time = options().begin;
        option._scope._begin._tick = 0;
        option._scope._end._segment = UINT_MAX;
        option._scope._end._time = options().end;
        option._scope._end._tick = 0;
        option._system_id = 0;
        option._transaction_wise = false;
        option._unit_count = options().count;

        _adaptor.set_event_query_mode(_channel, G2SEARCH_G2_QUERY::TEXT_IN);
        return _adaptor.request_text_in_log_search(_channel, option);
    }
    bool requestTextInNext()
    {
        return _adaptor.request_text_in_log_search_next(_channel);
    }
    bool requestClipcopy(const G2EVENT& event, int index, int size)
    {
        if (g2_spot_is_valid(&event._spot)) {
            G2TIME_SPAN tsBegin = { 0 };
            G2TIME_SPAN tsEnd = { 0 };
            tsBegin._seconds = 10;
            tsEnd._minutes = 3;
            G2TIME begin = g2_time_subtract_span(&event._spot._time, &tsBegin);
            G2TIME end = g2_time_plus_span(&event._spot._time, &tsEnd);
            int segment = event._spot._segment;
            std::set<int> cameras;
            G2CHANNEL_SET c = event._associated_channels;
            if (options().camera >= 0) {
                for (int i = 0, size = c._len; i < size; ++i) {
                    if (c._channels[i] == options().camera) {
                        cameras.insert(options().camera);
                        break;
                    }
                }
            }
            if (cameras.empty()) {
                std::set<int>(c._channels, c._channels + c._len).swap(cameras);
            }
            std::wstring filename = options().filename;
            if (filename.empty() != true && size > 1) {
                filename += L"_#" + boost::lexical_cast<std::wstring>(index + 1);
            }
            return _saver.startup(_adaptor, filename, _channel, begin, end, segment, cameras, options().replace);
        }
        return false;
    }
    bool processClipcopy()
    {
        bool ret = true;
        for (int i = 0, size = static_cast<int>(_eventList.size()); ret && i < size; ++i) {
            if (requestClipcopy(_eventList[i], i, size)) {
                while (_channel >= 0) {
                    if (_saver.isDisconnected()) {
                        _channel = -1;
                        ret = false;
                    }
                    else if (_saver.isRequestSize()) {
                        _saver.requestSize();
                    }
                    else if (_saver.isRequestCancel()) {
                        _saver.requestCancel();
                    }
                    else if (_saver.isFinished()) {
                        ret = _saver.isCompleted();
                        break;
                    }
                    else {
                        sleep(1);
                    }
                }
                _saver.cleanup();
            }
            else {
                ret = false;
            }
        }
        return ret;
    }
public:
    virtual void on_g2search_g2_connected(G2HSEARCH_G2 handle, int channel)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_connected" << std::endl;
        }
        scopedSection section(_cs);
        int count_camera = 0;
        G2_PRODUCT_INFO pi;
        if (_adaptor.get_product_info(channel, pi)) {
            count_camera = pi.device.count_camera;
        }
        std::set<int> channels;
        for (int i = 0; i < count_camera; ++i) {
            channels.insert(i);
        }
        _adaptor.set_camera_list_interest(channel, channels);
    }
    virtual void on_g2search_g2_disconnected(G2HSEARCH_G2 handle, int channel, G2DISCONNECT_REASON::TYPE reason)
    {
        if (g_verbose) {
            G2STRING_128 str;
            g2_get_string_disconnect_reason(reason, &str);
            std::wcout << L"on_g2search_g2_disconnected: " << str._string << L" (" << reason << L")" << std::endl;
        }
        if (reason != G2DISCONNECT_REASON::LOGOUT) {
            _lastError = ERROR_STATUS_CONNECT_FAILED;
        }
        scopedSection section(_cs);
        _channel = -1;
    }
    virtual void on_g2search_g2_query_options_search_base(G2HSEARCH_G2 handle, int channel, G2SEARCH_G2_OPTIONS_SEARCH_BASE& options) {}
    virtual void on_g2search_g2_query_options_player(G2HSEARCH_G2 handle, int channel, G2SEARCH_G2_OPTIONS_PLAYER& options) {}
    virtual void on_g2search_g2_receive_record_time_info_load(G2HSEARCH_G2 handle, int channel, const G2RECORD_TIME_INFO& rti) {}
    virtual void on_g2search_g2_receive_record_time_info_load_end(G2HSEARCH_G2 handle, int channel, G2RECORD_TIME_INFO::RESOLUTION resolution, G2RECORD_TIME_INFO::COMMAND command)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_receive_record_time_info_load_end" << std::endl;
        }
        if (command == G2RECORD_TIME_INFO::INIT) {
            if (_status == STATUS_READY) {
                _status = STATUS_INIT;
            }
        }
    }
    virtual void on_g2search_g2_receive_frame_data(G2HSEARCH_G2 handle, int channel, const G2FRAME& frame) {}
    virtual void on_g2search_g2_receive_text_in(G2HSEARCH_G2 handle, int channel, const G2EVENT& ei)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_receive_text_in" << std::endl;
        }
        _eventList.push_back(ei);
        _status = STATUS_CLIPCOPY;
    }
    virtual void on_g2search_g2_receive_event(G2HSEARCH_G2 handle, int channel, const G2EVENT& ei) {}
    virtual void on_g2search_g2_receive_anpr(G2HSEARCH_G2 handle, int channel, const G2EVENT& ei) {}
    virtual void on_g2search_g2_receive_notify_command_begin(G2HSEARCH_G2 handle, int channel, G2PLAYER::COMMAND_AND_SPEED command) {}
    virtual void on_g2search_g2_receive_notify_command_end(G2HSEARCH_G2 handle, int channel, G2PLAYER::COMMAND_AND_SPEED command) {}
    virtual void on_g2search_g2_receive_notify_play_speed_changed(G2HSEARCH_G2 handle, int channel, G2PLAYER::COMMAND_AND_SPEED speed) {}
    virtual void on_g2search_g2_receive_notify_frame_not_found(G2HSEARCH_G2 handle, int channel, G2SPOT& spot, G2PLAYER::PRECISION::TYPE precision) {}
    virtual void on_g2search_g2_receive_notify_out_of_scope(G2HSEARCH_G2 handle, int channel, G2PLAYER::OUT_OF_SCOPE::TYPE status) {}
    virtual void on_g2search_g2_receive_notify_get_rollback_info(G2HSEARCH_G2 handle, int channel, G2ROLLBACK_INFO& rbi) {}
    virtual void on_g2search_g2_receive_notify_player_error(G2HSEARCH_G2 handle, int channel, G2PLAYER::PLAYER_ERROR::TYPE error) {}
    virtual void on_g2search_g2_receive_event_log_load_end(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list) {}
    virtual void on_g2search_g2_receive_event_log_load_stop(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list) {}
    virtual void on_g2search_g2_receive_text_in_log_load_end(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_receive_text_in_log_load_end: (" << list.size() << ")" << std::endl;
        }
        if (list.empty()) {
            _lastError = ERROR_STATUS_EMPTY_TEXTIN;
            _adaptor.disconnect(channel);
            return;
        }
        _eventList = list;
        _status = STATUS_CLIPCOPY;
    }
    virtual void on_g2search_g2_receive_text_in_log_load_stop(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list)
    {
        if (g_verbose) {
            std::cout << "on_g2search_g2_receive_text_in_log_load_stop" << std::endl;
        }
        _lastError = ERROR_STATUS_STOP_TEXTIN;
        _adaptor.disconnect(channel);
    }
    virtual void on_g2search_g2_receive_anpr_record_load_end(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list) {}
    virtual void on_g2search_g2_receive_anpr_record_load_stop(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list) {}
    virtual void on_g2search_g2_receive_gps_data_record_load_end(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list) {}
    virtual void on_g2search_g2_receive_gps_data_record_load_stop(G2HSEARCH_G2 handle, int channel, const std::vector<G2EVENT>& list) {}
    virtual void on_g2search_g2_receive_scope_list(G2HSEARCH_G2 handle, int channel,  const std::vector<G2SCOPE>& scopes, G2SEARCH_G2_SCOPE_TYPE::TYPE type) {}
    virtual void on_g2search_g2_receive_spot_list(G2HSEARCH_G2 handle, int channel, const std::vector<G2SPOT>& spots) {}
    virtual void on_g2search_g2_receive_no_recorded_data(G2HSEARCH_G2 handle, int channel) {}
    virtual void on_g2search_g2_receive_db_info(G2HSEARCH_G2 handle, int channel, const G2SEARCH_G2_REMOTE_DB& di) {}
    virtual void on_g2search_g2_receive_db_info_external(G2HSEARCH_G2 handle, int channel, const std::vector<G2SEARCH_EXTERNAL_DISK>& dis) {}
    virtual void on_g2search_g2_receive_db_selected(G2HSEARCH_G2 handle, int channel, unsigned int id, G2SEARCH_G2_REMOTE_DB::DB_SELECT_RESULT result) {}
    virtual void on_g2search_g2_receive_virtual_channelmap(G2HSEARCH_G2 handle, int channel) {}
    virtual void on_g2search_g2_require_prepare_rollback(G2HSEARCH_G2 handle, int channel, bool prepare) {}
    virtual void on_g2search_g2_probe_session_profile(G2HSEARCH_G2 handle, int channel, const G2PROBE_SESSION_PROFILE& probe) {}
};

//////////////////////////////////////////////////////////////////////////

G2TIME toG2TIME(std::string str)
{
    typedef boost::char_separator<char> sep_t;
    typedef boost::tokenizer<sep_t>     tokenizer_t;

    G2TIME time;
    g2_time_make_invalid(&time);

    boost::trim(str);
    boost::replace_all(str, "-", ",");
    boost::replace_all(str, " ", ",");
    boost::replace_all(str, ":", ",");
    boost::replace_all(str, "/", ",");

    sep_t sep(",");
    tokenizer_t tok(str, sep);
    std::vector<std::string> list(tok.begin(), tok.end());
    if (list.size() == 6) {
        int year = boost::lexical_cast<int>(list[0]);
        int mon  = boost::lexical_cast<int>(list[1]);
        int day  = boost::lexical_cast<int>(list[2]);
        int hour = boost::lexical_cast<int>(list[3]);
        int min  = boost::lexical_cast<int>(list[4]);
        int sec  = boost::lexical_cast<int>(list[5]);
        g2_time_from_elements(&time, year, mon, day, hour, min, sec, 0);
    }
    return time;
}

int _tmain(int argc, _TCHAR* argv[])
{
    boost::program_options::options_description options_desc("tester_app_textin_clip_saver");
    options_desc.add_options()
        ("help,h",                                                      "display current help message")
        ("address,a",   boost::program_options::wvalue<std::wstring>(), "server(device) address ip:port")
        ("user",        boost::program_options::wvalue<std::wstring>(), "user account id")
        ("password",    boost::program_options::wvalue<std::wstring>(), "user account password")
        ("camera",      boost::program_options::wvalue<int>(),          "camera channel(or number) of device (default: -1)")
        ("textin",      boost::program_options::wvalue<int>(),          "text-in channel(or number) of device (default: -1)")
        ("unity",       boost::program_options::wvalue<bool>(),         "unity port (default: true)")
        ("filename",    boost::program_options::wvalue<std::wstring>(), "filename (default: empty)")
        ("keyword",     boost::program_options::wvalue<std::wstring>(), "text-in search keyword")
        ("replace",     boost::program_options::wvalue<bool>(),         "replace file if exist (default: true)")
        ("count",       boost::program_options::wvalue<int>(),          "text-in search unit count (default: 1)")
        ("begin",       boost::program_options::value<std::string>(),   "begin time (ex. 2019-01-01 00:00:00)")
        ("end",         boost::program_options::value<std::string>(),   "end time   (ex. 2019-12-31 23:59:59)")
        ("longtime",                                                    "display year, month, day")
        ("verbose",                                                     "display console message")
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

    G2NETWORK_INFO ni       = { 0 };
    std::wstring address    = L"";
    unsigned short port     = 0;
    std::wstring user       = L"";
    std::wstring password   = L"";
    int camera              = -1;
    int textin              = -1;
    bool unity              = true;
    G2TIME begin            = { 0 };
    G2TIME end              = { 0 };
    std::wstring filename   = L"";
    std::wstring keyword    = L"";
    bool replace            = true;
    bool need_help          = false;
    int count               = 1;

    g2_time_make_invalid(&begin);
    g2_time_make_invalid(&end);

    if (options.empty()) need_help = true;
    if (options.count("address")) {
        std::wstring a = options["address"].as<std::wstring>();
        size_t pos = a.find(L':');
        if (pos != std::wstring::npos) {
            address = a.substr(0, pos);
            if (pos < a.length()) {
                try {
                    port = boost::lexical_cast<unsigned short>(a.substr(pos + 1));

                }
                catch (boost::bad_lexical_cast&) {}
                catch (...) {}
            }
        }
    }
    if (address.empty() || port == 0) {
        need_help = true;
    }
    if (options.count("help") || need_help) {
        std::cout << std::endl;
        std::cout << options_desc << std::endl;
        std::cout << "sample: tester_app_textin_clip_saver --address \"127.0.0.1:8016\" --user \"admin\" --password \"\" --camera 0 --textin 0 --unity true --filename \"filename\" --keyword \"sn_number\" " << std::endl;
        return 0;
    }
    if (options.count("user")) {
        user = options["user"].as<std::wstring>();
    }
    if (options.count("password")) {
        password = options["password"].as<std::wstring>();
    }
    if (options.count("camera")) {
        camera = options["camera"].as<int>();
    }
    if (options.count("textin")) {
        textin = options["textin"].as<int>();
    }
    if (options.count("unity")) {
        unity = options["unity"].as<bool>();
    }
    if (options.count("filename")) {
        filename = options["filename"].as<std::wstring>();
    }
    if (options.count("keyword")) {
        keyword = options["keyword"].as<std::wstring>();
    }
    if (options.count("replace")) {
        replace = options["replace"].as<bool>();
    }
    if (options.count("count")) {
        count = options["count"].as<int>();
        count = __max(1, count);
        count = __min(count, 5);
    }
    if (options.count("longtime")) {
        g_longtime = true;
    }
    if (options.count("verbose")) {
        g_verbose = true;
    }
    if (options.count("begin")) {
        begin = toG2TIME(options["begin"].as<std::string>());
    }
    if (options.count("end")) {
        end = toG2TIME(options["end"].as<std::string>());
    }

    ni._address_type = G2NETWORK_INFO::ADDRESS_TYPE_IPV4;
    ni._port[G2NETWORK_INFO::SEARCH_PORT] = port;
    swprintf(ni._address,   sizeof(ni._address)  / sizeof(ni._address[0]),  L"%s", address.c_str());
    swprintf(ni._user_id,   sizeof(ni._user_id)  / sizeof(ni._user_id[0]),  L"%s", user.c_str());
    swprintf(ni._password,  sizeof(ni._password) / sizeof(ni._password[0]), L"%s", password.c_str());

    //////////////////////////////////////////////////////////////////////

    g2_main_app_initialize(G2LANGUAGE_ID::ENGLISH);
    g2_main_verbose_set_level(G2MAIN_VERBOSE::LEVEL_ERROR);

    AdaptorFixture fixture;
    fixture.options().ni = ni;
    fixture.options().camera = camera;
    fixture.options().textin = textin;
    fixture.options().unity = unity;
    fixture.options().camera = camera;
    fixture.options().begin = begin;
    fixture.options().end = end;
    fixture.options().filename = filename;
    fixture.options().keyword = keyword;
    fixture.options().replace = replace;
    fixture.options().count = count;
    int ret = fixture.operation();

    g2_main_app_finalize();

    //////////////////////////////////////////////////////////////////////

    std::cout << "> result: " << AdaptorFixture::toErrorString(ret).c_str() << std::endl;

    if (g_verbose) {
        std::cout << "\npress any key.." << std::endl;
        getchar();
    }

    return ret;
}
