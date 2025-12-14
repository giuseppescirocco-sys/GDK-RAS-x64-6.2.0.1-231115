// device_info_manager.cpp : implementation file
//

#include "stdafx.h"
#include "device_info_manager.h"
#include "control/device_tree.h"

///////////////////////////////////////////////////////////////////////////////

namespace client {

    const wchar_t* const DAT_FILE = L"Tester_G2ClientGDK_RAS.dat";

device_info_manager::device_info_manager()
{
    import_from_file();
}

device_info_manager::~device_info_manager()
{
    export_to_file();
}

///////////////////////////////////////////////////////////////////////////////

void device_info_manager::import_from_file()
{
    CString strFolderPath;
    {
        CString s;
        ::GetModuleFileName(nullptr, s.GetBuffer(MAX_PATH), MAX_PATH);
        s.ReleaseBuffer();

        int32_t pos = s.ReverseFind(_T('\\'));
        if (pos != -1) {
            strFolderPath = s.Left(pos + 1);
        }
    }

    strFolderPath += DAT_FILE;

    CFile file;
    if (file.Open(strFolderPath, CFile::modeRead)) {
        CArchive ar(&file, CArchive::load);
        uint32_t size = 0;
        bool fclear = false;

        try {
            CString bom_str;
            int32_t version = VERSION_UNKNOWN;

            ar.ReadString(bom_str);
            if (bom_str == s_version_bom) {
                ar >> version;
            }
            if (version == VERSION_UNKNOWN) {
                ar.GetFile()->SeekToBegin();
            }

            ar >> size;
            for (uint32_t i = 0; i < size; ++i) {
                device_info data;
                ar.ReadString(data._site);
                ar.ReadString(data._address);
                ar.ReadString(data._id);
                ar.ReadString(data._password);
                ar >> data._adminPort;
                ar >> data._watchPort;
                ar >> data._searchPort;
                ar >> data._audioPort;
                ar >> data._unityPort;

                if (version >= VERSION_1_0_1) {
                    ar >> data._useFen;
                    ar >> data._fenPort;
                    ar.ReadString(data._fenAddress);
                }
                if (data._site.IsEmpty() == false) _repo.add(data);
            }
        }
        catch (CFileException *fe) {
            fe->ReportError();
            fclear = true;
        }
        catch (CArchiveException *ae) {
            ae->ReportError();
            fclear = true;
        }
        catch (...) {
            fclear = true;
        }

        ar.Close();
        file.Close();

        if (fclear) {
            _repo.clear();
            CFile::Remove(strFolderPath);
        }
    }
}

void device_info_manager::export_to_file()
{
    CString strFolderPath;
    {
        CString s;
        ::GetModuleFileName(nullptr, s.GetBuffer(MAX_PATH), MAX_PATH);
        s.ReleaseBuffer();

        int32_t pos = s.ReverseFind(_T('\\'));
        if (pos != -1) {
            strFolderPath = s.Left(pos + 1);
        }
    }

    strFolderPath += DAT_FILE;

    CFile file;
    if (file.Open(strFolderPath, CFile::modeCreate | CFile::modeWrite)) {
        CArchive ar(&file, CArchive::store);
        bool fremove = false;

        try {
            ar.WriteString(s_version_bom);
            ar << VERSION;
            ar << (int32_t)_repo.size();

            for (const auto& e : _repo) {
                ar.WriteString(e._site);
                ar.WriteString(e._address);
                ar.WriteString(e._id);
                ar.WriteString(e._password);
                ar << e._adminPort;
                ar << e._watchPort;
                ar << e._searchPort;
                ar << e._audioPort;
                ar << e._unityPort;
                ar << e._useFen;
                ar << e._fenPort;
                ar.WriteString(e._fenAddress);
            }
        }
        catch (CFileException *fe) {
            fe->ReportError();
            fremove = true;
        }
        catch (CArchiveException *ae) {
            ae->ReportError();
            fremove = true;
        }
        catch (...) {
            fremove = true;
        }

        ar.Close();
        file.Close();

        if (fremove) {
            CFile::Remove(strFolderPath);
        }
    }
}

//////////////////////////////////////////////////////////////////////////

void device_info_manager::set_device_tree(std::shared_ptr<client::device_tree> tree)
{
    _tree = tree;
    update();
}

bool device_info_manager::add(const value_type& data, bool is_dvr)
{
    bool res = false;
    if (data._site.IsEmpty() != true) {
        if (_tree) {
            if (_repo.add(data)) {
                res = _tree->append_device(data._site, is_dvr);
            }
        }
    }
    return res;
}

bool device_info_manager::add_child(const key_type& site, const CString& child, int32_t channel, bool is_camera)
{
    bool res = false;
    if (child.IsEmpty() != true) {
        if (_tree) {
            value_type data;
            if (get_info(site, data)) {
                res = _tree->append_device_child(site, child, channel, is_camera);
            }
        }
    }
    return res;
}

bool device_info_manager::remove_child(const key_type& site, int32_t channel)
{
    bool res = false;
    if (_tree) {
        value_type data;
        if (get_info(site, data)) {
            res = _tree->remove_device_child(site, channel);
        }
    }
    return res;
}

bool device_info_manager::remove_children(const key_type& site)
{
    bool res = false;
    if (_tree) {
        value_type data;
        if (get_info(site, data)) {
            res = _tree->remove_device_children(site);
        }
    }
    return res;
}

bool device_info_manager::modify_child(const key_type& site, const CString& child, int32_t channel, bool isCamera)
{
    return add_child(site, child, channel, isCamera);
}

bool device_info_manager::remove_selected()
{
    bool res = false;
    if (_tree) {
        auto selected = _tree->selected_device();
        if (selected.IsEmpty() != true) {
            if (_repo.remove(selected)) {
                res = _tree->remove_device(selected);
            }
        }
    }
    return res;
}

bool device_info_manager::modify(const key_type& key, const value_type& data)
{
    bool res = false;
    if (key.IsEmpty() != true && data._site.IsEmpty() != true) {
        if (_tree) {
            if (_repo.modify(key, data)) {
                res = _tree->modify_device(key, data._site);
            }
        }
    }
    return res;
}

bool device_info_manager::get_info(const key_type& key, value_type& data)
{
    bool res = false;
    auto itr = _repo.find(key);
    if (itr != _repo.end()) {
        data = *itr;
        res = true;
    }
    return res;
}

bool device_info_manager::get_child_info(const key_type& key, int32_t channel, CString& text)
{
    return _tree ? _tree->get_child_text(key, channel, text) : false;
}

CString device_info_manager::selected_site()
{
    return _tree ? _tree->selected_device() : CString();
}

bool device_info_manager::has_children(const key_type& key)
{
    return _tree ? _tree->has_children(key) : false;
}

void device_info_manager::update()
{
    if (_tree) {
        _tree->clear();

        for (const auto& e : _repo) {
            _tree->append_device(e._site);
        }
    }
}

void device_info_manager::clear()
{
    if (_tree) {
        _repo.clear();
        _tree->clear();
    }
}

}   // end of client

///////////////////////////////////////////////////////////////////////////////


// <EOF>

