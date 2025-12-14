// g2_define_rest.h : header file
//

#ifndef _G2_DEFINE_REST_H_
#define _G2_DEFINE_REST_H_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "g2_define.h"

#ifdef __cplusplus
extern "C" {
#endif

///////////////////////////////////////////////////////////////////////////////

struct G2REST_API_HEADERS {
    struct HEADER {
        G2STRING_VL _key;
        G2STRING_VL _value;
    };
    const HEADER* _ptr;
    unsigned int _len;
};

struct G2REST_API_BODY {
    const unsigned char* _ptr;
    unsigned int _len;
};

struct G2REST_API_REQUEST {
    enum {
        METHOD_UNKNOWN  = 0,
        METHOD_OPTIONS,
        METHOD_GET,
        METHOD_HEAD,
        METHOD_POST,
        METHOD_PUT,
        METHOD_DELETE,
        METHOD_TRACE,
        METHOD_CONNECT,
    };
    G2STRING_VL _method;
    G2STRING_VL _uri;
    G2REST_API_HEADERS _headers;
    G2REST_API_BODY _body;
};

struct G2REST_API_RESPONSE {
    enum {
        STATUS_CODE_UNKNOWN                         = 0,
        STATUS_CODE_CONTINUE                        = 100,
        STATUS_CODE_SWITCHING_PROTOCOLS             = 101,
        STATUS_CODE_OK                              = 200,
        STATUS_CODE_CREATED                         = 201,
        STATUS_CODE_ACCEPTED                        = 202,
        STATUS_CODE_NON_AUTHORITATIVE_INFORMATION   = 203,
        STATUS_CODE_NO_CONTENT                      = 204,
        STATUS_CODE_NOT_MODIFIED                    = 304,
        STATUS_CODE_BAD_REQUEST                     = 400,
        STATUS_CODE_UNAUTHORIZED                    = 401,
        STATUS_CODE_FORBIDDEN                       = 403,
        STATUS_CODE_NOT_FOUND                       = 404,
        STATUS_CODE_METHOD_NOT_ALLOWED              = 405,
        STATUS_CODE_INTERNAL_SERVER_ERROR           = 500,
    };
    G2STRING_VL _status;
    G2REST_API_HEADERS _headers;
    G2REST_API_BODY _body;
};

///////////////////////////////////////////////////////////////////////////////

#ifdef __cplusplus
}
#endif

#endif // !_G2_DEFINE_REST_H_

