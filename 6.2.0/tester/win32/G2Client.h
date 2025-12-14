// G2Client.h : header file
//

#pragma once

#ifndef __AFXWIN_H__
    #error "include 'stdafx.h' before including this file for PCH"
#endif

#include "resource.h"       // main symbols

//////////////////////////////////////////////////////////////////////////

class CG2ClientApp : public CWinApp {
public:
    CG2ClientApp();
    virtual ~CG2ClientApp();

    static CG2ClientApp& get();
protected:
    bool _isinitialized;
    bool _isfinalize;
public:
    void set_initialized();
    void set_finalize();

    bool is_initialized()  const { return _isinitialized;    }
    bool is_finalize()     const { return _isfinalize;       }

    const bool& get_initialized_ref() const { return _isinitialized; }
public:
    BOOL InitInstance() override;

    DECLARE_MESSAGE_MAP()

    afx_msg void OnAppAbout();
};

//////////////////////////////////////////////////////////////////////////

extern CG2ClientApp g_app;

namespace client {

    using app = CG2ClientApp;

}   // end of client

inline client::app& client::app::get()
{
    return g_app;
}

///////////////////////////////////////////////////////////////////////////////


// <EOF>

