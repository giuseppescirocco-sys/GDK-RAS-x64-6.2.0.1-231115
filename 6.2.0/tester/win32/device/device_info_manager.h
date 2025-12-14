// device_info_manager.h : header file
//

#ifndef _GDK_TESTER_CPP_RAS_DEVICE_INFO_MANAGER_H
#define _GDK_TESTER_CPP_RAS_DEVICE_INFO_MANAGER_H
///////////////////////////////////////////////////////////////////////////////

// MS compatible compilers support #pragma once.
#if defined(_MSC_VER) && (_MSC_VER >= 1020)
#pragma once
#endif

#include "device_info_repository.h"

#include <memory>

///////////////////////////////////////////////////////////////////////////////

namespace client {

    class device_tree;

    class device_info_manager {
    public:
        device_info_manager();
        virtual ~device_info_manager();
    public:
        enum Version : int32_t {
            VERSION_UNKNOWN = 0,
            VERSION_1_0_0,
            VERSION_1_0_1,
            VERSION = VERSION_1_0_1
        };

        static constexpr wchar_t s_version_bom[] = { 0x1D, 0x15, 0xEF, 0xBF, 0 };
    public:
        using value_type = device_info_repository::valueType;
        using key_type   = device_info_repository::keyType;
    private:
        device_info_repository _repo;
        std::shared_ptr<client::device_tree> _tree;
    private:
        void import_from_file();
        void export_to_file();
    public:
        void set_device_tree(std::shared_ptr<client::device_tree> tree);
    public:
        bool add(const value_type& data, bool is_dvr = true);
        bool add_child(const key_type& site, const CString& child, int32_t channel, bool is_camera = true);
        bool remove_child(const key_type& site, int32_t channel);
        bool remove_children(const key_type& site);
        bool modify_child(const key_type& site, const CString& child, int32_t channel, bool is_camera = true);
        bool remove_selected();
        bool modify(const key_type& key, const value_type& data);
        bool get_info(const key_type& key, value_type& data);
        bool get_child_info(const key_type& key, int32_t channel, CString& text);

        CString selected_site();
        bool has_children(const key_type& key);
        void update();
        void clear();
    };

}   // end of client

///////////////////////////////////////////////////////////////////////////////
#endif  // _GDK_TESTER_CPP_RAS_DEVICE_INFO_MANAGER_H


// <EOF>

